#include "Backend/Face/FaceRecognition.hpp"
#include <opencv2/opencv.hpp>

class Mouse {
public:
    Mouse(const cv::Mat& faces, FaceRecognition& faceRec);
    static void onMouse(int event, int x, int y, int flags, void *userdata);
    void handleMouseEvent(int event, int x, int y, int flags);
    void setFaces(cv::Mat& faces);
    bool getIsClickedFace();
    void setIsClickedFace(bool clickedFace);
    int getClickedFaceIndex();
    void setClickedFaceIndex(int clickedFaceIndex);


private:
    cv::Mat faces_;
    FaceRecognition& faceRec_;
    bool isClickedFace_;
    int clickedFaceIndex_;
};
