#include "Backend/Face/FaceTrackerMOSSE.hpp"
#include "Backend/Logger/logger.hpp"
#include <exception>
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/core/base.hpp>
#include <opencv2/imgproc.hpp>
extern Logger logger;
/** ISSUE - NOT INTEGRATED PROPERLY **/
FaceTrackerMOSSE::FaceTrackerMOSSE()
    : mainFace_(cv::Mat()), sigma_(0.125f * 4), dftWindow_(cv::Mat()),
      numeratorOfMOSSEFilterTotal_(cv::Mat()),
      denominatorOfMOSSEFilterTotal_(cv::Mat()), mosseFilter_(cv::Mat()),
      boundingBox_(cv::Rect()), spacialResponse_(cv::Mat()), dftResponse_(cv::Mat()), isFaceTracked_(false) {
    logger.log(INFO, "FaceTrackerMOSSE constructor initialised");
}

cv::Mat FaceTrackerMOSSE::getMainFace() {
    if (mainFace_.empty()) {
        logger.log(WARNING, "Main Face empty - FaceTrackerMOSSE");
    }
    /** Getting amin face from YuNet **/
    return mainFace_;
}

bool isValidBoundingBox(const cv::Mat& frame, const cv::Rect& faceRect) {
    bool rectChecks = faceRect.width > 0 && faceRect.height > 0 && faceRect.x >=0 && faceRect.y >= 0 && (faceRect.x + faceRect.width) <= frame.cols && (faceRect.y + faceRect.height) <= frame.rows; 
    if (!rectChecks) {
        logger.log(ERROR, "Invalid Bounding Box - FaceTrackerMOSSE");
        return false;
    }
    if (frame.empty()) {
        logger.log(ERROR, "Frame empty - FaceTrackerMOSSE");
    }
    return true;
}

void FaceTrackerMOSSE::setMainFaceBoundingBox(cv::Mat frame,
                                              cv::Mat yuNetMainFace) {
    int x = static_cast<int>(yuNetMainFace.at<float>(0));
    int y = static_cast<int>(yuNetMainFace.at<float>(1));
    int w = static_cast<int>(yuNetMainFace.at<float>(2));
    int h = static_cast<int>(yuNetMainFace.at<float>(3));
    boundingBox_ = cv::Rect(x, y, w, h);
    // Clamp bounding box to image bounds to prevent out-of-range errors
    boundingBox_ &= cv::Rect(0, 0, frame.cols, frame.rows);
    if (isValidBoundingBox(frame, boundingBox_)) {
        mainFace_ = frame(boundingBox_).clone();
    } else {
        logger.log(ERROR, "Invalid bounding box or frame size too small");
        return;
    }

}

void FaceTrackerMOSSE::preprocess() {
    logger.log(INFO, "FaceTrackerMOSSE - Preprocess called");
    // cv::Mat greyscaleMainFace = cv::Mat();
    // cv::cvtColor(mainFace_, greyscaleMainFace, cv::COLOR_BGR2GRAY);
    // greyscaleMainFace = mainFace_;
    /** mainFace_ only has one channel so it is greyscale already **/
    /** Convert greyscaleMainFace to float **/
    cv::Mat greyscaleMainFaceFloat = cv::Mat();
    mainFace_.convertTo(greyscaleMainFaceFloat, CV_32F);
    logger.log(INFO, "Main Face Converted");

    /** Hanning Window **/
    int noOfCols = greyscaleMainFaceFloat.cols;
    int noOfRows = greyscaleMainFaceFloat.rows;

    cv::Mat hannX(1, noOfCols, CV_32F);
    cv::Mat hannY(noOfRows, 1, CV_32F);

    try {
        for (int i = 0; i < noOfCols; i++) {
            hannX.at<float>(0, i) =
                0.5f * (1.0f - std::cos(2.0f * CV_PI * i / (noOfCols - 1)));
        }
        for (int i = 0; i < noOfRows; i++) {
            hannY.at<float>(i, 0) =
                0.5f * (1.0f - std::cos(2.0f * CV_PI * i / (noOfRows - 1)));
        }
    } catch (const std::exception &e) {
        logger.log(ERROR, "Hanning Window Error - FaceTrackerMOSSE");
        logger.log(ERROR, "OpenCV Exception: " + std::string(e.what()));
    }
    cv::Mat hann2D = hannY * hannX;
    cv::Mat windowedFace = greyscaleMainFaceFloat.mul(hann2D);
    logger.log(INFO, "Hanning Window completed");

    /** Gaussian Kernel **/
    cv::Mat gauss2D = cv::Mat();
    cv::Mat gauss2DFloat = cv::Mat();
    try {
        cv::Mat gaussX =
            cv::getGaussianKernel(greyscaleMainFaceFloat.cols, sigma_, CV_32F);
        cv::Mat gaussY =
            cv::getGaussianKernel(greyscaleMainFaceFloat.rows, sigma_, CV_32F);
        gauss2D = gaussY * gaussX.t();
        if (gauss2D.size() != greyscaleMainFaceFloat.size()) {
            cv::resize(gauss2D, gauss2D, greyscaleMainFaceFloat.size());
        }
        gauss2D.convertTo(gauss2DFloat, CV_32F);

    } catch (const std::exception &e) {
        logger.log(ERROR, "Gaussian Kernel Error - FaceTrackerMOSSE");
        logger.log(ERROR, "OpenCV Exception: " + std::string(e.what()));
    }
    logger.log(INFO, "Gaussian Kernel completed");

    /** Discrete Fourier Transform **/
    cv::Mat dftGauss = cv::Mat();
    cv::Mat dftWindow = cv::Mat();

    cv::dft(windowedFace, dftWindow, cv::DFT_COMPLEX_OUTPUT);
    cv::dft(gauss2DFloat, dftGauss, cv::DFT_COMPLEX_OUTPUT);
    dftWindow_ = dftWindow;

    /** Complex Conjugate of dftWindow **/
    /** true in mulSpectrums is for Conjugate = true **/
    cv::Mat currentNumeratorOfMOSSEFilter = cv::Mat();
    cv::Mat currentDenominatorOfMOSSEFilter = cv::Mat();
    mulSpectrums(dftGauss, dftWindow, currentNumeratorOfMOSSEFilter, 0, true);
    mulSpectrums(dftWindow, dftWindow, currentDenominatorOfMOSSEFilter, true);
    std::cout << "Numerator total size: " << numeratorOfMOSSEFilterTotal_.size()
              << ", channels: " << numeratorOfMOSSEFilterTotal_.channels()
              << std::endl;
    std::cout << "Current numerator size: "
              << currentNumeratorOfMOSSEFilter.size()
              << ", channels: " << currentNumeratorOfMOSSEFilter.channels()
              << std::endl;

    if (!numeratorOfMOSSEFilterTotal_.empty()) {
        if (numeratorOfMOSSEFilterTotal_.size() ==
                currentNumeratorOfMOSSEFilter.size() &&
            numeratorOfMOSSEFilterTotal_.type() ==
                currentNumeratorOfMOSSEFilter.type()) {
            numeratorOfMOSSEFilterTotal_ += currentNumeratorOfMOSSEFilter;
            denominatorOfMOSSEFilterTotal_ += currentDenominatorOfMOSSEFilter;
        } else {
            std::cerr << "Mismatch in numerator sizes or types!" << std::endl;
        }
    } else {
        numeratorOfMOSSEFilterTotal_ = currentNumeratorOfMOSSEFilter.clone();
        denominatorOfMOSSEFilterTotal_ =
            currentDenominatorOfMOSSEFilter.clone();
    }

    cv::divide(numeratorOfMOSSEFilterTotal_, denominatorOfMOSSEFilterTotal_,
               mosseFilter_);

    logger.log(INFO, "Tracker Preprocess concluded");

    /** Not finished **/
}

cv::Point2f FaceTrackerMOSSE::getDisplacementFromInputFrame_() {
    cv::mulSpectrums(dftWindow_, mosseFilter_, dftResponse_, 0, false);
    cv::dft(dftResponse_, spacialResponse_,
            cv::DFT_INVERSE | cv::DFT_REAL_OUTPUT | cv::DFT_SCALE);

    /** Max Value **/
    cv::Point maxValuePoint = cv::Point();
    cv::minMaxLoc(spacialResponse_, nullptr, nullptr, nullptr, &maxValuePoint);

    cv::Point2f centre(spacialResponse_.cols / 2.0f,
                       spacialResponse_.rows / 2.0f);
    cv::Point2f displacement(static_cast<float>(maxValuePoint.x) - centre.x,
                             static_cast<float>(maxValuePoint.y) - centre.y);
    return displacement;
}

void FaceTrackerMOSSE::getNewBoundingBox_() {
    cv::Point2f displacement = getDisplacementFromInputFrame_();
    boundingBox_.x = displacement.x;
    boundingBox_.y = displacement.y;
}

cv::Mat FaceTrackerMOSSE::visualiseNewBoundingBox(cv::Mat &annotatedFrame) {
    getNewBoundingBox_();
    static cv::Scalar faceRectColour = cv::Scalar(255, 255, 0); // BGR
    cv::rectangle(annotatedFrame, boundingBox_, faceRectColour, 2);
    cv::Rect textOnFaceRect(boundingBox_.x,
                            (boundingBox_.y + boundingBox_.height),
                            boundingBox_.width, 60);
    cv::rectangle(annotatedFrame, textOnFaceRect, cv::Scalar(0, 255, 0),
                  cv::FILLED);
    std::string mainFaceTrackedText = "Face being tracked";
    int fontFace = cv::FONT_HERSHEY_COMPLEX;
    double fontScale = 1.5;
    int thickness = 2;
    int baseline = 0;
    cv::Size textSize = cv::getTextSize(mainFaceTrackedText, fontFace,
                                        fontScale, thickness, &baseline);
    cv::Point textOrg(
        textOnFaceRect.x + (textOnFaceRect.width - textSize.width) / 2,
        textOnFaceRect.y + (textOnFaceRect.height + textSize.height) / 2);
    cv::putText(annotatedFrame, mainFaceTrackedText, textOrg, fontFace,
                fontScale, cv::Scalar(0, 0, 255), thickness);

    return annotatedFrame;
}

 float FaceTrackerMOSSE::getPSR() {
     if (dftResponse_.empty()) {
         cv::mulSpectrums(dftWindow_, mosseFilter_, dftResponse_, 0, false);
     }
     if (spacialResponse_.empty()) {
         cv::dft(dftResponse_, spacialResponse_, cv::DFT_INVERSE | cv::DFT_REAL_OUTPUT | cv::DFT_SCALE);
     }

     /** Find Peak location and value **/
     double peakValue = 0;
     cv::Point peakLocation = cv::Point();
     cv::minMaxLoc(spacialResponse_, nullptr, &peakValue, nullptr, &peakLocation);

     int windowSize = 11;
     int halfWindowSize = windowSize/2;

     /** Mask to isolate peak **/
     cv::Mat mask = cv::Mat::ones(spacialResponse_.size(), CV_8U);
     int y1Mask = std::max(peakLocation.y - halfWindowSize, 0);
     int y2Mask = std::min(peakLocation.y + halfWindowSize + 1, spacialResponse_.rows);
     int x1Mask = std::max(peakLocation.x - halfWindowSize, 0);
     int x2Mask = std::min(peakLocation.x + halfWindowSize + 1, spacialResponse_.cols);

     mask(cv::Range(y1Mask, y2Mask), cv::Range(x1Mask, x2Mask)) = 0;

     cv::Scalar meanSideLobes = cv::Scalar();
     cv::Scalar stdSideLobes = cv::Scalar();
     cv::meanStdDev(spacialResponse_, meanSideLobes, stdSideLobes, mask);

     /** PSR **/
   if (stdSideLobes[0] > 1e-5) {
       float psr = static_cast<float>((peakValue - meanSideLobes[0]) / stdSideLobes[0]);
       return psr;
   } else {
       return 0.0f;
   }

 }

bool FaceTrackerMOSSE::getIsFaceTracked() {
    return isFaceTracked_;
}

void FaceTrackerMOSSE::setIsFaceTracked(bool isFaceTracked) {
    isFaceTracked_ = isFaceTracked;
}

void FaceTrackerMOSSE::update() {
    getDisplacementFromInputFrame_();
    float psr = getPSR();
    if (psr >= 8.0f) {
        getNewBoundingBox_();
        setIsFaceTracked(true);
    } else {
        logger.log(WARNING, "Tracking lost. Reinitialising YuNet.");
        setIsFaceTracked(false);
    }
}
