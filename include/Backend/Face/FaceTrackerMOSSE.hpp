#include <opencv2/core.hpp>
class FaceTrackerMOSSE {
  public:
    FaceTrackerMOSSE();
    cv::Mat getMainFace();
    void preprocess();
    void setMainFaceBoundingBox(cv::Mat frame, cv::Mat yuNetMainFace);
    cv::Mat visualiseNewBoundingBox(cv::Mat &frame);
    float getPSR();
    bool getIsFaceTracked();
    void setIsFaceTracked(bool isFaceTracked);
    void update();

  private:
    cv::Mat mainFace_;
    double sigma_;
    cv::Mat dftWindow_;
    cv::Mat numeratorOfMOSSEFilterTotal_; /** cv::Mat::zeros(size, CV_32F); **/
    cv::Mat denominatorOfMOSSEFilterTotal_;
    cv::Mat mosseFilter_;
    cv::Rect boundingBox_;
    cv::Mat spacialResponse_;
    cv::Mat dftResponse_;
    bool isFaceTracked_;

    void getNewBoundingBox_();
    cv::Point2f getDisplacementFromInputFrame_();

};
