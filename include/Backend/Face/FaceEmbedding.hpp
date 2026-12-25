#pragma once
#include "Backend/Face/Models/ArcFace.hpp"

class FaceEmbedding {
public:
    FaceEmbedding();
    bool saveEmbedding(cv::Mat embedding);
    cv::Mat extractSpecificEmbedding(cv::Mat selectedFace, cv::Mat frame);
    
    /** SEE HOW FaceTracking works with User **/
    float getSimilarityWithEmbedding(cv::Mat selectedFace, cv::Mat frame);


private:
    cv::Mat reference_;
    ArcFace faceEmbedModel_;
    bool modelLoaded_;

    void loadModel_();



};
