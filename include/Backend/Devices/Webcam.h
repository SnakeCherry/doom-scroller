#pragma once
#include <opencv2/videoio.hpp>

class Webcam {
public:
    Webcam(int cameraIndex = 0);
    ~Webcam();
    void release(); 

    bool isOpen() const;
    cv::Mat getFrame();

    int getPrimaryWebcamWidth();
    int getPrimaryWebcamHeight();
    

private:
    int cameraIndex_;
    cv::VideoCapture capture_;
    int primaryWebcamWidth_;
    int primaryWebcamHeight_;


};
