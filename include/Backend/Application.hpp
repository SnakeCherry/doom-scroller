#pragma once
#include "Backend/Face/FaceRecognition.hpp"
#include "Backend/Face/FaceEmbedding.hpp"
#include "Backend/Face/FaceTrackerMOSSE.hpp"
#include "Backend/Scroll/Scroll.hpp"
#include "Backend/Devices/Webcam.h"
#include "Backend/Devices/Mouse.hpp"

class Application {
public:
    Application();
    ~Application();
    void run();
    void shutdown();
	void setIsLowPerformanceMode(bool lowPerformanceMode);

private:
    /** unique_ptr since the value changes after the constructor of Application has been initialised **/
    std::unique_ptr<Webcam> webcam_;
    FaceRecognition faceRec_;
    std::unique_ptr<Scroll> scroll_;
    std::unique_ptr<Mouse> mouse_;
    FaceEmbedding faceEmbed_;
    cv::Mat selectionFrame_;
    std::string windowName_;
    uint64 frameCounter_;
	bool isLowPerformanceMode_;

    cv::Mat frameWithGuideBox_(cv::Mat annotatedFaces);
    void initWindow_();
    void setup_();                                      
    void minimise_();                                   
    cv::Mat setMainFace_(cv::Mat frame, cv::Mat faces); 
    void scrollWithMainFace_();                         
    bool findMainFace_(cv::Mat frame);
    void runMainApp_();
	bool getIsLowPerformanceMode_();

	
 
 
 
 
 
};

enum class AppState {
    FaceSelection,
    Running,
    Minimising,
    Exiting
};

