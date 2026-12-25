#include <sys/file.h>
#import <Cocoa/Cocoa.h>
#import <ApplicationServices/ApplicationServices.h>
#include "Backend/Face/Models/YuNet.hpp"
#include "Backend/Devices/Webcam.h"
#include "Backend/Logger/logger.hpp"
#include <opencv2/imgproc.hpp>
#include <chrono>
#include <iostream>
#include <fcntl.h>
#include <stdexcept>
#include <string>
Logger logger;

void check(bool ok) {
    if (!ok) throw std::runtime_error("Head Feeds self-test failed");
}

struct Gesture {
    double centre=0, height=0, start=0, last=-1, fired=-2;
    int samples=0, pending=0;
    bool armed=false;
    int update(double t,double y,double h) {
        if (h<40 || (last>=0 && t-last>.45)) *this=Gesture{};
        if (h<40) return 0;
        last=t;
        if (!armed && samples<12) {
            if (!samples || fabs(y-centre)>h*.05) {
                samples=0;
                start=t;
            }
            centre+=(y-centre)/(samples+1);
            height+=(h-height)/(samples+1);
            if (++samples==12) {
                if(t-start<.55) samples=11;
                else { armed=true; std::cerr<<"Ready. Move down or up, then centre.\n"; }
            }
            return 0;
        }
        double offset=(y-centre)/height;
        int dir=offset>.10?1:offset<-.10?-1:0;
        if(!armed) {
            if(fabs(offset)>.045) start=t;
            else if(t-start>=.18 && t-fired>=.75) armed=true;
            return 0;
        }
        if(pending!=dir) { pending=dir; start=t; }
        if(dir && t-start>=.14) {
            armed=false; pending=0; fired=start=t;
            return dir;
        }
        return 0;
    }
};

bool allowed(NSString *url) {
    NSURLComponents *u=[NSURLComponents componentsWithString:url];
    NSString *host=u.host.lowercaseString, *p=u.path;
    if(![u.scheme isEqual:@"https"]) return false;
    if([host isEqual:@"www.instagram.com"] || [host isEqual:@"instagram.com"])
        return [p hasPrefix:@"/reels/"] || [p hasPrefix:@"/reel/"] || [p isEqual:@"/reels"];
    return ([host isEqual:@"www.tiktok.com"] || [host isEqual:@"tiktok.com"]) &&
        ([p isEqual:@"/"] || [p isEqual:@"/foryou"] || [p isEqual:@"/following"] ||
        ([p hasPrefix:@"/@"] && [p containsString:@"/video/"]));
}

void navigate(int dir) {
    NSWorkspace *ws=NSWorkspace.sharedWorkspace;
    NSRunningApplication *app=ws.frontmostApplication;
    if(![app.bundleIdentifier isEqual:@"com.brave.Browser"]) {
        std::cerr<<"Gesture detected. Bring Brave to the front.\n";
        return;
    }
    NSDictionary *error=nil;
    NSAppleScript *script=[[NSAppleScript alloc] initWithSource:
        @"tell application \"Brave Browser\" to get URL of active tab of front window"];
    NSString *url=[script executeAndReturnError:&error].stringValue;
    if(error) { std::cerr<<"Cannot check Brave tab. Check Automation permissions.\n"; return; }
    if(!url || !allowed(url) || ws.frontmostApplication.processIdentifier!=app.processIdentifier) {
        std::cerr<<"Gesture detected. Focus a supported Reels or TikTok tab.\n";
        return;
    }
    for(bool down : {true,false}) {
        auto event=CGEventCreateKeyboardEvent(nullptr,dir>0?125:126,down);
        if(!event) { std::cerr<<"Cannot create key event.\n"; return; }
        CGEventSetFlags(event,0);
        CGEventPostToPid(app.processIdentifier,event);
        CFRelease(event);
    }
    std::cerr<<(dir>0 ? "Down" : "Up")<<" arrow posted to Brave. Return to centre.\n";
}

int main(int argc,char **argv) try {
 @autoreleasepool {
    if(argc!=2 || (std::string(argv[1])!="--test" && std::string(argv[1])!="--watch")) {
        std::cerr<<"Usage: EYE-feed --test | --watch\n";
        return 2;
    }
    bool test=std::string(argv[1])=="--test";
    YuNet detector("models/face_detection_yunet_2023mar.onnx");
    if(test) {
        cv::Mat blank=cv::Mat::zeros(320,320,CV_8UC3), faces;
        detector.detect(blank,faces);
        check(faces.empty());
        Gesture g;
        for(int i=0;i<15;i++) check(!g.update(i*.06,100,100));
        check(!g.update(.95,114,100));
        check(g.update(1.12,114,100)==1);
        for(int i=12;i<25;i++) check(!g.update(i*.1,115,100));
        g.update(2.5,100,100); g.update(2.7,100,100);
        check(!g.update(2.8,85,100));
        check(g.update(3,85,100)==-1);
        g.update(3.1,0,0);
        check(!g.armed && !g.samples);
        check(allowed(@"https://www.instagram.com/reels/") && allowed(@"https://www.tiktok.com/foryou"));
        check(!allowed(@"https://www.instagram.com/direct/") && !allowed(@"https://www.tiktok.com.example.org/"));
        std::cout<<"Detector, gesture and URL tests passed\n";
        return 0;
    }
    int lock=open(argv[0],O_RDONLY);
    if(lock<0 || flock(lock,LOCK_EX|LOCK_NB)!=0) {
        std::cerr<<"Cannot lock tracker. If already running, switch feeds in Brave.\n"; return 1;
    }
    if(!CGPreflightPostEventAccess() && !CGRequestPostEventAccess()) {
        std::cerr<<"Allow Accessibility in System Settings and relaunch.\n"; return 1;
    }
    Webcam camera(0);
    Gesture g;
    std::cerr<<"Hold still facing the camera. Ctrl-C here stops tracking.\n";
    while(true) @autoreleasepool {
        auto frame=camera.getFrame();
        if(frame.empty()) return 1;
        cv::Mat small,faces;
        cv::resize(frame,small,{640,cvRound(640.*frame.rows/frame.cols)});
        detector.setInputSize(small.size());
        detector.detect(small,faces);
        double now=std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        if(faces.rows!=1 || faces.at<float>(0,14)<.85) {
            // Brief dropouts must not erase calibration or count toward a gesture.
            g.pending=0;
            if(g.samples>=12) g.start=now;
            if(faces.rows>1 || now-g.last>.45) g=Gesture{};
            continue;
        }
        int dir=g.update(now,(faces.at<float>(0,5)+faces.at<float>(0,7))/2,faces.at<float>(0,3));
        if(dir) navigate(dir);
    }
 }
} catch(const std::exception &e) { std::cerr<<e.what()<<"\n"; return 1; }
