#pragma once
#include <opencv2/tracking.hpp>

class FaceTracker {
  public:
    FaceTracker(int faceID, const cv::Rect2d &bbox, const cv::Mat &embedding,
                const std::string &identity, cv::Ptr<cv::Tracker> tracker,
                int lastSeenFrame, const cv::Mat& frame, const cv::Mat& currentYuNetFace, bool isUserFound);

    const int getFaceID();
    const cv::Rect2d& getBBox() const;
    const cv::Mat& getCurrentEmbedding() ;
    const std::string& getIdentity() ;
    cv::Ptr<cv::Tracker> getTracker() ;
    const int getLastSeenFrame();
    const cv::Mat& getIdentityEmbedding() const;
    bool getIsUserFound();
    const cv::Mat& getCurrentYuNetFace();

    const float similarToFile(const cv::Mat& fileEmbedding) ;
    const float similarToIdentity();
        //Since both embeddings are normalised, it is (a)(b)cosTheta = cosTheta since (a)(b) = 1

    void setIsUserFound(bool isUserFound);
    void setBBox(const cv::Rect2d& newBox);
    void setIdentity(const std::string& identity);
    void setLastSeenFrame(int frameIndex);
    void setCurrentEmbedding(const cv::Mat& embedding);
    void setIdentityEmbedding(const cv::Mat& embedding);
    void setCurrentYuNetFace(const cv::Mat& currentYuNetFace);

    const std::string details(); 
    void reInitTracker(const cv::Mat& frame, const cv::Rect2d& newBox);

  private:
    int faceID_;
    cv::Rect2d bbox_;
    cv::Mat currentEmbedding_;
    cv::Mat identityEmbedding_;
    std::string identity_;
    cv::Ptr<cv::Tracker> tracker_;
    int lastSeenFrame_;
    bool isUserFound_;
    cv::Mat currentYuNetFace_;
};
