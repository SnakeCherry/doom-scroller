#include "Backend/Logger/logger.hpp"
#include "Backend/Face/FaceTracker.hpp"
#include <opencv2/tracking.hpp>
#include <sstream>

extern Logger logger;

FaceTracker::FaceTracker(int faceID, const cv::Rect2d &bbox,
                         const cv::Mat &embedding, const std::string &identity,
                         cv::Ptr<cv::Tracker> tracker, int lastSeenFrame,
                         const cv::Mat &frame, const cv::Mat &currentYuNetFace,  bool isUserFound = false)
    : faceID_(faceID), bbox_(bbox), currentEmbedding_(embedding.clone()),
      identity_(identity), lastSeenFrame_(lastSeenFrame),
      isUserFound_(isUserFound), currentYuNetFace_(currentYuNetFace) {

    if (tracker) {
        tracker_ = tracker;
    } else {
        tracker_ = cv::TrackerKCF::create();
        logger.log(INFO, "Tracker Created");
    }

    if(!frame.empty() && bbox_.width > 0 && bbox_.height > 0) {
        tracker_->init(frame, bbox_);
        logger.log(INFO,"Tracker initialised");
    }
    else {
        logger.log(WARNING, "Tracker not initialised due to empty frame");

    }

}

const int FaceTracker::getFaceID() { return faceID_; }

const cv::Rect2d &FaceTracker::getBBox() const { return bbox_; }

const cv::Mat &FaceTracker::getCurrentEmbedding() { return currentEmbedding_; }

const std::string &FaceTracker::getIdentity() { return identity_; }

cv::Ptr<cv::Tracker> FaceTracker::getTracker() { return tracker_; }

const int FaceTracker::getLastSeenFrame() { return lastSeenFrame_; }

const cv::Mat &FaceTracker::getIdentityEmbedding() const {
    return identityEmbedding_;
}

bool FaceTracker::getIsUserFound() { return isUserFound_; }

const cv::Mat& FaceTracker::getCurrentYuNetFace() {
    return currentYuNetFace_;
}

void FaceTracker::setCurrentYuNetFace(const cv::Mat& currentYuNetFace) {
    currentYuNetFace_ = currentYuNetFace;
}

void FaceTracker::setIsUserFound(bool isUserFound) {
    isUserFound_ = isUserFound;
}


void FaceTracker::setBBox(const cv::Rect2d &newBox) { bbox_ = newBox; }

void FaceTracker::setIdentity(const std::string &identity) {
    identity_ = identity;
}

void FaceTracker::setLastSeenFrame(int frameIndex) {
    lastSeenFrame_ = frameIndex;
}

void FaceTracker::setCurrentEmbedding(const cv::Mat &embedding) {
    currentEmbedding_ = embedding.clone();
}


void FaceTracker::setIdentityEmbedding(const cv::Mat &embedding) {
    identityEmbedding_ = embedding.clone();
}

const float FaceTracker::similarToFile(const cv::Mat& fileEmbedding) {
    if (currentEmbedding_.empty() || fileEmbedding.empty()) {
        logger.log(ERROR, "Empty embedding for dot product");
        return -1.0f;
    } else if(currentEmbedding_.size != fileEmbedding.size || currentEmbedding_.type() != fileEmbedding.type()) {
        logger.log(ERROR, "Embedded sizes/types do not match for dot product");
        std::ostringstream ss;
        ss << "Matrix Size of Current Embedding: " << currentEmbedding_.size() << " , Current Embedding type: "
            << currentEmbedding_.type() << "\n" << "Matrix Size of File Embed: " << fileEmbedding.size() << " , File Embed type: " << fileEmbedding.type();
        std::string logMessage = ss.str();
        logger.log(ERROR, logMessage);

    }
    return currentEmbedding_.dot(fileEmbedding);
}

const float FaceTracker::similarToIdentity() {
    if (currentEmbedding_.empty()) {
        logger.log(ERROR, "Empty embedding of current embedding for dot product");
        return -1.0f;
    }
    return currentEmbedding_.dot(identityEmbedding_);
}

const std::string FaceTracker::details() {
    std::ostringstream oss;
    oss << "ID: " << faceID_ << "\n"
        << "Identity: " << identity_ << "\n"
        << "Bbox: [" << bbox_.x << ", " << bbox_.y << ", " << bbox_.width
        << ", " << bbox_.height << "]";
    return oss.str();
}

// void FaceTracker::reInitTracker(const cv::Mat &frame,
//                                 const cv::Rect2d &newBox) {
//     //tracker_ = cv::TrackerKCF::create();
//     //KCF is too slow
//     //MOSSE looks to be the next one
//     tracker_ = cv::TrackerKCF::create();
// 
//     tracker_->init(frame, newBox);
//     bbox_ = newBox;
// }

// void updateTracker(std::map<int, TrackedFace> trackedFacesbyID, cv::Mat
// &frame,
//                    int currentFrameIndex) {
//     std::vector<int> toRemove;
//     for (auto &[id, trackedFace] : trackedFacesbyID) {
//         cv::Rect2d updatedBox;
//         bool ok = trackedFace.getTracker()->update(frame, updatedBox);
//         if (ok) {
//             trackedFace.setBBox(updatedBox);
//             trackedFace.setLastSeenFrame(currentFrameIndex);
//         } else {
//             toRemove.push_back(id);
//         }
//     }
//     for (int id : toRemove) {
//         trackedFacesbyID.erase(id);
//     }
// }
//
//
