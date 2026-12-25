#include "Backend/Devices/Webcam.h"
#include "Backend/Logger/logger.hpp"
#include <iostream>
#include <stdexcept>

extern Logger logger;

Webcam::Webcam(int cameraIndex): cameraIndex_(cameraIndex) {
    logger.log(INFO, "Webcam CONSTRUCTOR called");
    //Open Camera
    capture_.open(cameraIndex_);

    if (!isOpen()) {
        logger.log(ERROR, "Failed to open webcam");
        throw std::runtime_error("Camera failed to open");
    }
    logger.log(INFO, "Camera opened successfully");

    
}

Webcam::~Webcam() {
    logger.log(INFO, "Webcam DESTRUCTOR called");
}

bool Webcam::isOpen() const {
    if (!capture_.isOpened() ) {
        logger.log(ERROR, "Unable to open the camera");
        return false;
    }
    return true;
}

cv::Mat Webcam::getFrame() {
    if (!isOpen()) {
        logger.log(ERROR, "Attempted to get frame, but camera not open");
        return cv::Mat();
    }
    cv::Mat frame = cv::Mat();
    capture_.read(frame);
    if (frame.empty()) {
        logger.log(ERROR, "Blank Frame grabbed");
        return cv::Mat();
    }
    return frame;
}

void Webcam::release() {
    capture_.release();
    logger.log(INFO, "Webcam released");
}

int Webcam::getPrimaryWebcamWidth() {
    int width = static_cast<int>(capture_.get(cv::CAP_PROP_FRAME_WIDTH));
    if (width <= 0) {
        logger.log(ERROR, "Webcam width is less than or equal to 0");
    }
    return width;
}

int Webcam::getPrimaryWebcamHeight() {
    int height = static_cast<int>(capture_.get(cv::CAP_PROP_FRAME_HEIGHT));
    if (height <= 0) {
        logger.log(ERROR, "Webcam height is less than or equal to 0");
    }
    return height;
}
