#include "Backend/Face/FaceRecognition.hpp"
#include "Backend/Devices/Webcam.h"
#include "Backend/Face/Models/YuNet.hpp"
#include "Backend/Logger/logger.hpp"
#include "Backend/Utils/Utils.h"
#include <opencv2/opencv.hpp>
#include <sstream>

extern Logger logger;
std::string yuNetModelPath = "models/face_detection_yunet_2023mar.onnx";

FaceRecognition::FaceRecognition(Webcam &webcam, cv::Mat faces)
    : webcam_(webcam), /** Passing by reference **/
      faces_(std::move(faces)), faceDetector_(yuNetModelPath),
      modelLoaded_(false), isBaseCoordinateSet_(false), baseCoordinate_(0.0f),
      bestFaceIndex_(-1) {
    loadModel_();
}

void FaceRecognition::loadModel_() {

    if (!utils::fileExists(yuNetModelPath)) {
        logger.log(ERROR, "Model not found at location " + yuNetModelPath);
        return;
    }

    try {
        modelLoaded_ = true;
        logger.log(INFO, "YuNet Model loaded successfully");
    } catch (const std::exception &e) {
        logger.log(ERROR, "YuNet model failed to load properly: " +
                              std::string(e.what()));
    }
}

cv::Mat FaceRecognition::detectFaces(cv::Mat frame) {
    faces_.release();
    if (frame.empty()) return {};
    cv::Mat faces;
    faceDetector_.setInputSize(frame.size());
    faceDetector_.detect(frame, faces);
    logger.log(INFO, "Faces matrix size: " + std::to_string(faces.rows) +
                         " rows, " + std::to_string(faces.cols) + " columns.");
    if (faces.empty()) {
        logger.log(ERROR,
                   "No Face Data returned from faces - Face Matrix EMPTY!");
        return cv::Mat();
    }
    // faces.rows = no of faces
    // Data about each face is a row in the 2D array of faces
    if (faces.rows == 0) {
        logger.log(ERROR, "No Faces Found");
        return cv::Mat();
    } else if (faces.rows > 0) {
        std::ostringstream logMessageStream;
        logMessageStream << "Detected " << faces.rows << " face(s)";
        std::string logMessage = logMessageStream.str();
        logger.log(INFO, logMessage);
    }
    // std::ostringstream logMessageStream2;
    // oss << "Faces Data: " << faces;
    // std::string logMessage2 = oss.
    // logger.log(INFO, logMessage2);

    faces_ = faces;
    return faces_;
}

cv::Mat FaceRecognition::visualiseFaces(const cv::Mat& frame) {

    /*  @param faces detection results stored in a 2D cv::Mat of shape
     * [num_faces, 15]
     *  - 0-1: x, y of bbox top left corner
     *  - 2-3: width, height of bbox
     *  - 4-5: x, y of right eye (blue point in the example image)
     *  - 6-7: x, y of left eye (red point in the example image)
     *  - 8-9: x, y of nose tip (green point in the example image)
     *  - 10-11: x, y of right corner of mouth (pink point in the example
     * image)
     *  - 12-13: x, y of left corner of mouth (yellow point in the example
     * image)
     *  - 14: face score
     */
    logger.log(INFO, "Annotating Faces - VisualiseFaces");
    static cv::Scalar faceRectColour = cv::Scalar(0, 255, 0);
    static std::vector<cv::Scalar> landmark_colour{
        cv::Scalar(255, 0, 0), // right eye
        cv::Scalar(0, 0, 255), // left eye
        cv::Scalar(0, 255, 0)  // Nose tip
    };
    // auto annotated_faces = webcam.getFrame().clone();
    cv::Mat annotatedFaces = frame.clone();
    if (annotatedFaces.empty()) {
        logger.log(ERROR, "Empty Frame from Webcam");
        return cv::Mat();
    }

    for (int i = 0; i < faces_.rows; ++i) {
        if (faces_.cols < 15) {
            std::ostringstream oss;
            oss << "Invalid Face Matrix. Expected at least 15 columns. Actual "
                   "no. of columns: "
                << faces_.cols;
            std::string logMessage = oss.str();
            logger.log(ERROR, logMessage);
            continue; // Skip face
        }
        /** LEFT TOP CORNER OF RECT (height 0 is at the top of the screen, width 0 is left) **/
        int x_1 = static_cast<int>(faces_.at<float>(i, 0));
        int y_1 = static_cast<int>(faces_.at<float>(i, 1));
        int widthOfFaceRect = static_cast<int>(faces_.at<float>(i, 2));
        int heightOfFaceRect = static_cast<int>(faces_.at<float>(i, 3));

        if ((x_1 >= 0 && x_1 + widthOfFaceRect <= annotatedFaces.cols) &&
            (y_1 >= 0 && y_1 + heightOfFaceRect <= annotatedFaces.rows)) {

            cv::rectangle(annotatedFaces, cv::Rect(x_1, y_1, widthOfFaceRect, heightOfFaceRect),
                          faceRectColour, 2);
        } else {
            std::ostringstream oss;
            oss << "Invalid Bounding Box for face " << i;
            std::string logMessageStream = oss.str();
            logger.log(WARNING, logMessageStream);
        }

        // Confidence
        // BGR
        static cv::Scalar textColour(255, 102, 178);
        float conf = faces_.at<float>(i, 14);
        int heightOfConfRect = 40;
        cv::Rect confOnFaceRect(x_1, (y_1 - heightOfConfRect), widthOfFaceRect, heightOfConfRect);
        cv::rectangle(annotatedFaces, confOnFaceRect, cv::Scalar(0,255,0), cv::FILLED);
        std::string confText = cv::format("%.4f", conf);
        int fontFaceForConf = cv::FONT_HERSHEY_DUPLEX;
        double fontScaleForConf = 1;
        int thicknessForConf = 2;
        int baselineForConf = 0;
        cv::Size confSize = cv::getTextSize(confText,fontFaceForConf, fontScaleForConf, thicknessForConf, &baselineForConf);
        cv::putText(annotatedFaces, cv::format("%.4f", conf),
                    cv::Point(x_1  + (widthOfFaceRect - confSize.width) / 2, y_1 - (confSize.height / 2)), fontFaceForConf, fontScaleForConf,
                    textColour, thicknessForConf);

        for (int j = 0; j < landmark_colour.size(); j++) {
            int x = static_cast<int>(faces_.at<float>(i, 2 * j + 4));
            int y = static_cast<int>(faces_.at<float>(i, 2 * j + 5));
            cv::circle(annotatedFaces, cv::Point(x, y), 2, landmark_colour[j],
                       2);
        }

        if (faces_.rows == 1) {
            cv::Rect textOnFaceRect(x_1, (y_1 + heightOfFaceRect), widthOfFaceRect, 60);
            cv::rectangle(annotatedFaces, textOnFaceRect, cv::Scalar(0,255,0), cv::FILLED);
            std::string mainFaceText = "User Face";
            int fontFace = cv::FONT_HERSHEY_COMPLEX;
            double fontScale = 1.5;
            int thickness = 2;
            int baseline = 0;
            cv::Size textSize = cv::getTextSize(mainFaceText, fontFace, fontScale, thickness, &baseline);
            cv::Point textOrg(textOnFaceRect.x + (textOnFaceRect.width - textSize.width) / 2 , textOnFaceRect.y + (textOnFaceRect.height + textSize.height) /2 );
            cv::putText(annotatedFaces, mainFaceText, textOrg, fontFace, fontScale, textColour, thickness);
        }
    }
    return annotatedFaces;
}

int FaceRecognition::findIDofLargestConfScore() {
    if (faces_.empty() || faces_.rows == 0) {
        logger.log(ERROR, "No confidence scores to process");
        return -1;
    }
    int best_face_id = 0;
    float max_conf = faces_.at<float>(0, 14);
    float conf = 0.0f;
    for (int i = 0; i < faces_.rows; i++) {
        float conf = faces_.at<float>(i, 14);
        if (conf > max_conf) {
            max_conf = conf;
            best_face_id = i;
        }
        std::ostringstream logMessageStream;
        logMessageStream << "Best Face ID is " << best_face_id
                         << " with confidence score: " << max_conf;
        std::string logMessage = logMessageStream.str();
        logger.log(INFO, logMessage);
    }
    return best_face_id;
}

bool FaceRecognition::isModelLoaded() const { return modelLoaded_; }

void FaceRecognition::setBaseCoordinate(int faceIndex, bool reset) {
    constexpr int RIGHT_EYE = 5;
    if (isBaseCoordinateSet_ && !reset) {
        logger.log(INFO, "Base Coordinate already set - SKIP");
        return;
    }
    if (faceIndex >= 0 && faceIndex < faces_.rows) {
        baseCoordinate_ = (faces_.at<float>(faceIndex, RIGHT_EYE));

        isBaseCoordinateSet_ = true;
        logger.log(INFO, "Neutral Y set to " + std::to_string(baseCoordinate_));
    } else {
        logger.log(INFO, "Invalid Face Index for setting Base Coordinates");
    }
}

float FaceRecognition::getBaseCoordinate() { return baseCoordinate_; }

int FaceRecognition::getBestFaceIndex() { return bestFaceIndex_; }

void FaceRecognition::setBestFaceIndex(int currentBestFaceIndex) {
    bestFaceIndex_ = currentBestFaceIndex;
}

cv::Mat FaceRecognition::getFaces() { return faces_; }

void FaceRecognition::setFaces(cv::Mat faces) { faces_ = faces; }
