#include "Backend/Face/FaceRecognition.hpp"
#include "Backend/Devices/Mouse.hpp"
#include "Backend/Logger/logger.hpp"

extern Logger logger;

Mouse::Mouse(const cv::Mat& faces, FaceRecognition& faceRec) : faces_(faces), faceRec_(faceRec), isClickedFace_(false), clickedFaceIndex_(-1){}

void Mouse::setFaces(cv::Mat& faces) {
    faces_ = faces;
}

void Mouse::onMouse(int event, int x, int y, int flags, void *userdata) {
    Mouse* self = static_cast<Mouse*>(userdata);
    self->handleMouseEvent(event, x, y, flags);
}

void Mouse::handleMouseEvent(int event, int x, int y, int flags) {
    if (event == cv::EVENT_LBUTTONDOWN) {
        logger.log(INFO, "Left Button Down");
        // Find which face is closest to the clicked position (x, y)
        int selectedFaceIndex = -1;
        if (faces_.empty()) {
            logger.log(WARNING, "No Faces Data available for Mouse::handleMouseEvent");
        }
        for (int i = 0; i < faces_.rows; i++) {
                 const float *row = faces_.ptr<float>(i);
                 cv::Rect bbox(cv::Point(row[0], row[1]), cv::Size(row[2], row[3]));
        
                 if (bbox.contains(cv::Point(x, y))) {
                     logger.log(INFO, "Face clicked");
                     selectedFaceIndex = i;
                     break;
                 }
             }

        if (selectedFaceIndex != -1) {
            // Set the base coordinate for the selected face
            setClickedFaceIndex(selectedFaceIndex);
            setIsClickedFace(true);
            faceRec_.setBaseCoordinate(selectedFaceIndex, false);
        }
    }

}

bool Mouse::getIsClickedFace() {
    return isClickedFace_;
}

void Mouse::setIsClickedFace(bool clickedFace) {
    isClickedFace_ = clickedFace;
}

int Mouse::getClickedFaceIndex() {
    return clickedFaceIndex_;
}

void Mouse::setClickedFaceIndex(int clickedFaceIndex) {
    clickedFaceIndex_ = clickedFaceIndex;
}
