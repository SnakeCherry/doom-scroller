#pragma once
#include "Backend/Devices/Webcam.h"
#include "Backend/Face/Models/YuNet.hpp"

class FaceRecognition {

public:
    FaceRecognition(Webcam& webcam, cv::Mat faces);
    cv::Mat detectFaces(cv::Mat frame);
    cv::Mat visualiseFaces(const cv::Mat& frame);
    int findIDofLargestConfScore();
    bool isModelLoaded() const; 
    float getBaseCoordinate();
    void setBaseCoordinate(int faceIndex, bool reset);
    int getBestFaceIndex();
    void setBestFaceIndex(int currentBestFaceIndex);
    cv::Mat getFaces();
    void setFaces(cv::Mat faces);

private:
    Webcam& webcam_;
    cv::Mat faces_;
    YuNet faceDetector_;
    bool modelLoaded_;
    bool isBaseCoordinateSet_;
    float baseCoordinate_;
    int bestFaceIndex_;

    void loadModel_();
};
