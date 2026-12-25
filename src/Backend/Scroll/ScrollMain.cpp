#include "Backend/Face/FaceRecognition.hpp"
#include "Backend/Logger/logger.hpp"
#include "Backend/Scroll/Scroll.hpp"
#include "Backend/Scroll/ScrollController.h"
#include <cmath>
#include <sstream>

extern Logger logger;

Scroll::Scroll(cv::Mat mainFace, FaceRecognition &faceRec)
    : mainFace_(mainFace), faceRec_(faceRec), neutralY_(-1.0f),
      scrollDirection_(false), scrollSensitivity_(8.0f) {
    setFace_(mainFace);
}

cv::Mat Scroll::getMainFace() {
    return mainFace_;
}

void Scroll::setMainFace(cv::Mat newFace) { setFace_(newFace); }

bool Scroll::getScrollDirection() { return scrollDirection_; }

float Scroll::getNeutralY() { return neutralY_; }

void Scroll::setNeutralY(float newNeutralY) { 
    neutralY_ = newNeutralY; 
}

float Scroll::getChangeInPosition() {
    int RIGHT_EYE = 5;
    float current_eye_location = mainFace_.at<float>(0, RIGHT_EYE);
    float dY = current_eye_location - neutralY_;
    std::ostringstream oss;
    oss << "Change in Position: " << dY << " from " << neutralY_;
    std::string logMessage = oss.str();
    logger.log(INFO, logMessage);
    return dY;
}

void Scroll::setScrollDirection() {
    if (getChangeInPosition() > 0) {
        // DOWN
        scrollDirection_ = false;
        return;
    }
    // UP
    scrollDirection_ = true;
    return;
}

float Scroll::getScrollSensitivity() { return scrollSensitivity_; }

void Scroll::setScrollSensitivity() {
    /** Have a sensitivity bar to allow user to adjust the sensitivity **/
    scrollSensitivity_ = 1.2f; // TODO:Make it variable
}

/** ISSUE: Need to change neutral_y to position where face is first detected **/
int Scroll::setScrollLines() {
    /** SENSITIVITY BAR FOR HEAD MOVEMENT **/
    int dY = getChangeInPosition();
    int noOfLines = std::floor(dY / scrollSensitivity_);
    std::ostringstream logMessageStream;
    logMessageStream << "No of lines to scroll: " << noOfLines;
    std::string logMessage = logMessageStream.str();
    logger.log(INFO, logMessage);
    return noOfLines;
}

void Scroll::scrollPage() {
    const float SCROLL_THRESHOLD = 2.0f;
    int noOfLines = setScrollLines();
    std::string dir =
        (noOfLines > 0) ? "UP" : (noOfLines < 0 ? "DOWN" : "NONE");
    logger.log(INFO, "Simulating scroll direction: " + dir);
    if (std::fabs(noOfLines) > SCROLL_THRESHOLD) {
        if (noOfLines > -8 && noOfLines < 8) {
            noOfLines *= 0.375;
        }


        simulateScroll(-noOfLines);
        /** LOOK UP = SCROLL UP 
         *  LOOK DOWN = SCROLL DOWN **/ 
    }
}


// int haha() {
//
//     int scrollLines =
//         scrollUpOrDown(//MainFace, neutral_Y);
//     simulateScroll(-scrollLines / 8);
//
//     int scrollUpOrDown(const cv::Mat &mainFace, float neutral_Y) {
//         const float SCROLL_THRESHOLD = 30.0f;
//         float current_eye_location = (mainFace.at<float>(0, RIGHT_EYE));
//         float dY = current_eye_location - neutral_Y;
//         std::ostringstream logMessageStream;
//         logMessageStream
//             << "Difference between initial location and current location is "
//             << dY;
//         std::string logMessage = logMessageStream.str();
//         logger.log(INFO, logMessage);
//         if (dY > SCROLL_THRESHOLD) {
//             logger.log(INFO, "Scrolling Down");
//             return dY;
//         } else if (dY < -SCROLL_THRESHOLD) {
//             logger.log(INFO, "Scrolling Up");
//             return dY;
//         }
//         return 0;
//     }
//
//     float neutral_Y = -1.0f;
//     if (neutral_Y == -1.0f) {
//         std::ostringstream oss;
//     }
//     oss << "Neutral Y value: " << neutral_Y;
//     std::string logMessage = oss.str();
//     logger.log(INFO, logMessage);
//     cv::Mat currentFace = mainUserFace.getCurrentYuNetFace();
//     if (currentFace.empty()) {
//         logger.log(WARNING, "Current YuNet Face is empty");
//     }
//     if (currentFace.rows != 1 || currentFace.cols < 15) {
//         logger.log(ERROR, "Current YuNet Face Array is wrong size");
//     }
//     if (currentFace.type() != CV_32F) {
//         logger.log(ERROR, "YuNet Face Matrix must be of type CV_32F");
//     }
//     std::ostringstream logMessageStream;
//     logMessageStream << "\nCurrentFace: " << currentFace
//                      << "\nSize: " << currentFace.rows << ", "
//                      << currentFace.cols << "\nType: " << currentFace.type();
//     logMessage = logMessageStream.str();
//     logger.log(INFO, logMessage);
//     neutral_Y = (mainUserFace.getCurrentYuNetFace().at<float>(0, RIGHT_EYE));
//     std::ostringstream logMessageStream2;
//     logMessageStream2 << "Updated Y value: " << neutral_Y;
//     logMessage = logMessageStream2.str();
//     logger.log(INFO, logMessage);
// }
