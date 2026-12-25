#include "Backend/Application.hpp"
#include "Backend/Logger/logger.hpp"
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>


extern Logger logger;

AppState state_ = AppState::FaceSelection;

Application::Application()
    : webcam_(std::make_unique<Webcam>(0)),
      faceRec_(FaceRecognition(*webcam_, cv::Mat())),
      scroll_(std::make_unique<Scroll>(cv::Mat(), faceRec_)),
      mouse_(std::make_unique<Mouse>(cv::Mat(), faceRec_)),
      faceEmbed_(), windowName_("Face Window"),
      frameCounter_(0), isLowPerformanceMode_(false) {
    logger.log(INFO, "Application CONSTRUCTOR called");
}

/** Destructor automatically called **/
Application::~Application() {
    logger.log(INFO, "Application DESTRUCTOR called");
}

void Application::initWindow_() {
    cv::namedWindow(windowName_, cv::WINDOW_NORMAL);
    /** Allows User to resize the window **/
    logger.log(INFO, "Window Named");

    if (!cv::getWindowProperty(windowName_, cv::WND_PROP_VISIBLE)) {
        logger.log(ERROR, "Window creation failed or window not visible");
        return;
    }
    cv::setMouseCallback(windowName_, Mouse::onMouse, mouse_.get());
    logger.log(INFO, "Window initialised");
}

bool Application::getIsLowPerformanceMode_() { return isLowPerformanceMode_; }

void Application::setIsLowPerformanceMode(bool lowPerformanceMode) {
	isLowPerformanceMode_ = lowPerformanceMode;	
}

cv::Mat Application::frameWithGuideBox_(cv::Mat annotatedFaces) {
    /** Guide Box **/
    cv::Rect rect(10, 10, 620, 60);
    cv::rectangle(annotatedFaces, rect, cv::Scalar(255, 255, 255), cv::FILLED);
    std::string guideText = "Please click on the face which you wish to track";
    int fontFace = cv::FONT_HERSHEY_DUPLEX;
    double fontScale = 0.6;
    int thickness = 1;
    int baseline = 0;
    cv::Size textSize =
        cv::getTextSize(guideText, fontFace, fontScale, thickness, &baseline);
    cv::Point textOrg(rect.x + 10,
                      rect.y + (rect.height + textSize.height) / 2 - 5);
    cv::putText(annotatedFaces, guideText, textOrg, fontFace, fontScale,
                cv::Scalar(0, 0, 0), thickness);
    logger.log(INFO, "Guide Text provided");
    return annotatedFaces;
}

cv::Mat Application::setMainFace_(cv::Mat frame, cv::Mat faces) {
    auto preview = faceRec_.visualiseFaces(frame);
    if (faces.rows > 1 && !mouse_->getIsClickedFace()) {
        return frameWithGuideBox_(preview);
    }
    const int index = faces.rows == 1 ? 0 : mouse_->getClickedFaceIndex();
    mouse_->setIsClickedFace(false);
    if (index < 0 || index >= faces.rows) return preview;
    auto selected = faces.row(index);
    if (!faceEmbed_.saveEmbedding(faceEmbed_.extractSpecificEmbedding(selected, frame)))
        return preview;
    faceRec_.setBaseCoordinate(index, true);
    scroll_->setNeutralY(faceRec_.getBaseCoordinate());
    scroll_->setMainFace(selected);
    mouse_->setIsClickedFace(true);
    selectionFrame_.release();
    return preview;
}

void Application::setup_() {
    // Resolve clicks against the exact frame shown during waitKey.
    if (!mouse_->getIsClickedFace()) {
        selectionFrame_ = webcam_->getFrame();
        auto faces = faceRec_.detectFaces(selectionFrame_);
        mouse_->setFaces(faces);
    }
    auto faces = faceRec_.getFaces();
    if (faces.empty()) {
        mouse_->setIsClickedFace(false);
        if (!selectionFrame_.empty()) cv::imshow(windowName_, selectionFrame_);
        return;
    }
    cv::imshow(windowName_, setMainFace_(selectionFrame_, faces));
}

void Application::minimise_() {
    cv::Mat mainFace = scroll_->getMainFace();
    try {
        cv::resizeWindow(windowName_, 300, 150);
        runMainApp_();
        logger.log(INFO, "Main Face resized");

        // MainFace width: 277.123
        // MainFace height: 360.471
        // cv::resizeWindow(windowName_, static_cast<int>(mainFace.at<float>(0,
        // 2)) ,  static_cast<int>(mainFace.at<float>(0, 3)) - 10);
        // cv::imshow(windowName_, mainFaceResized);
    } catch (std::exception &e) {
        logger.log(ERROR, "OpenCV Exception: " + std::string(e.what()));
    }
    logger.log(INFO, "Window minimised");
}

bool Application::findMainFace_(cv::Mat frame) {
    cv::Mat faces = faceRec_.detectFaces(frame);
    float bestSimilarity = 0.0f;
    int bestFaceIndex = -1;
    for (int i = 0; i < faces.rows; i++) {
        float currentSimilarity =
            faceEmbed_.getSimilarityWithEmbedding(faces.row(i), frame);
        if (currentSimilarity > bestSimilarity) {
            bestSimilarity = currentSimilarity;
            bestFaceIndex = i;
        }
    }
    if (bestFaceIndex < 0) return false;
    faceRec_.setFaces(faces.row(bestFaceIndex));
    return true;
}

void Application::runMainApp_() {
    cv::Mat frame = webcam_->getFrame();
    if (frame.empty()) return;
    if ((isLowPerformanceMode_ && frameCounter_++ % 10 != 0) ||
        !findMainFace_(frame)) {
        cv::imshow(windowName_, frame);
        return;
    }
    scroll_->setMainFace(faceRec_.getFaces());
    const int lines = scroll_->scrollPage();
    auto preview = faceRec_.visualiseFaces(frame);
    const char* status = scroll_->waitingForNeutral() ? "Hold centre" :
                         lines > 0 ? "Scroll up" : lines < 0 ? "Scroll down" : "Neutral";
    cv::putText(preview, status, {16, 35}, cv::FONT_HERSHEY_SIMPLEX, 0.85,
                cv::Scalar(0, 255, 255), 2);
    cv::imshow(windowName_, preview);
}

void Application::run() {
    logger.log(INFO, "Application - run() function called");
    logger.log(INFO, "Program running");
    initWindow_();
    while (state_ != AppState::Exiting) {
        switch (state_) {
        case AppState::FaceSelection:
            setup_();
            logger.log(INFO, "Setup method finished");
            if (mouse_->getIsClickedFace()) {
                logger.log(INFO, "Setup finished. Switching to Running");
                state_ = AppState::Running;

                /** Disables Mouse Callback to stop further clicks **/
                cv::setMouseCallback(windowName_, nullptr, nullptr);
            } else {
                logger.log(ERROR, "Setup incorrectly concluded");
                // state_ = AppState::Exiting;
            }
            break;
        case AppState::Running:
            logger.log(INFO, "Main App running");
            runMainApp_();
            break;
        case AppState::Minimising:
            logger.log(INFO, "Minimised Main App running");
            minimise_();
        default:
            break;
        }

        // Press Escape to stop
        int key = cv::waitKey(30);
        /** https://theasciicode.com.ar/ascii-control-characters/escape-ascii-code-27.html **/
        if (key == 27 || cv::getWindowProperty(windowName_, cv::WND_PROP_VISIBLE) < 1) {
            logger.log(INFO, "Escape Key pressed");
            state_ = AppState::Exiting;
            break;
        } else if (key == 114 || key == 82) {
            /** Press r or R to reset **/
            logger.log(INFO, "Reset (R/r) key pressed");
            mouse_->setIsClickedFace(false);
            cv::setMouseCallback(windowName_, Mouse::onMouse, mouse_.get());
            state_ = AppState::FaceSelection;
        } else if (key == 'l' || key == 'L') {
            setIsLowPerformanceMode(!getIsLowPerformanceMode_());
        } else if ((key == 109 && (state_ != AppState::FaceSelection)) ||
                   (key == 77 && (state_ != AppState::FaceSelection))) {
            /** Press M or m to minimise **/
            logger.log(INFO, "Minimise (M/m) key pressed");
            state_ = AppState::Minimising;
        }
    }
}

void Application::shutdown() {
    logger.log(INFO, "Program has finished");
    // webcam_.release();
    cv::destroyAllWindows();
}
