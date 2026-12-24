#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

static std::string timestampNow() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

static void writeAlert(const std::string& type, const std::string& message) {
    std::ofstream log("logs/events.log", std::ios::app);
    const std::string line = "[" + timestampNow() + "] " + type + ": " + message;
    std::cout << "\nALERT: " << line << std::endl;
    if (log) log << line << '\n';
}

int main(int argc, char** argv) {
    // Usage: AI-Video-Surveillance.exe [camera-index-or-video-path-or-stream-url]
    cv::VideoCapture camera;
    if (argc > 1) {
        std::string source = argv[1];
        bool numeric = !source.empty();
        for (char c : source) if (!std::isdigit(static_cast<unsigned char>(c))) numeric = false;
        if (numeric) camera.open(std::stoi(source));
        else camera.open(source);
    } else {
        camera.open(0); // Default webcam. Pass an IP-camera stream URL as an argument.
    }

    if (!camera.isOpened()) {
        std::cerr << "Error: Could not open camera/video source.\n"
                  << "Try: AI-Video-Surveillance.exe 0\n"
                  << "Or pass a valid video path / IP-camera stream URL.\n";
        return 1;
    }

    cv::HOGDescriptor hog;
    hog.setSVMDetector(cv::HOGDescriptor::getDefaultPeopleDetector());

    cv::Ptr<cv::BackgroundSubtractor> background =
        cv::createBackgroundSubtractorMOG2(300, 35, true);

    cv::VideoWriter writer;
    bool saveVideo = false; // Set true to save processed footage.
    const int frameWidth = 960;
    const int frameHeight = 540;
    const int minMotionArea = 1800;

    std::chrono::steady_clock::time_point lastPersonAlert{};
    std::chrono::steady_clock::time_point lastMotionAlert{};
    const auto cooldown = std::chrono::seconds(10);

    cv::Mat frame, resized, motionMask;
    std::cout << "AI Video Surveillance started. Press Q in the video window to quit.\n";

    while (camera.read(frame)) {
        if (frame.empty()) break;
        cv::resize(frame, resized, cv::Size(frameWidth, frameHeight));

        // Human/pedestrian detection using OpenCV's built-in HOG + SVM model.
        std::vector<cv::Rect> people;
        std::vector<double> weights;
        hog.detectMultiScale(resized, people, weights, 0.0,
                             cv::Size(8, 8), cv::Size(16, 16), 1.05, 2.0, false);

        for (const auto& box : people) {
            cv::rectangle(resized, box, cv::Scalar(0, 220, 0), 2);
            cv::putText(resized, "Person", cv::Point(box.x, std::max(22, box.y - 8)),
                        cv::FONT_HERSHEY_SIMPLEX, 0.65, cv::Scalar(0, 220, 0), 2);
        }

        // Basic motion detection. Motion does not automatically mean suspicious activity.
        background->apply(resized, motionMask);
        cv::threshold(motionMask, motionMask, 250, 255, cv::THRESH_BINARY);
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
        cv::morphologyEx(motionMask, motionMask, cv::MORPH_OPEN, kernel);
        cv::dilate(motionMask, motionMask, kernel, cv::Point(-1, -1), 2);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(motionMask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        bool motionDetected = false;
        for (const auto& contour : contours) {
            if (cv::contourArea(contour) >= minMotionArea) {
                motionDetected = true;
                break;
            }
        }

        const auto now = std::chrono::steady_clock::now();
        if (!people.empty() && (lastPersonAlert.time_since_epoch().count() == 0 ||
                                now - lastPersonAlert >= cooldown)) {
            writeAlert("Human detected", std::to_string(people.size()) + " person(s) detected");
            lastPersonAlert = now;
        }
        if (motionDetected && (lastMotionAlert.time_since_epoch().count() == 0 ||
                               now - lastMotionAlert >= cooldown)) {
            writeAlert("Motion detected", "Movement detected in camera frame");
            lastMotionAlert = now;
        }

        const std::string status = "People: " + std::to_string(people.size()) +
                                   " | Motion: " + (motionDetected ? "YES" : "NO");
        cv::putText(resized, status, cv::Point(12, 30), cv::FONT_HERSHEY_SIMPLEX,
                    0.65, cv::Scalar(0, 255, 255), 2);

        if (saveVideo) {
            if (!writer.isOpened()) {
                writer.open("recordings/surveillance_output.avi",
                            cv::VideoWriter::fourcc('M', 'J', 'P', 'G'), 20.0,
                            cv::Size(frameWidth, frameHeight));
            }
            if (writer.isOpened()) writer.write(resized);
        }

        cv::imshow("AI Video Surveillance - C++", resized);
        cv::imshow("Motion Mask", motionMask);
        const int key = cv::waitKey(1);
        if (key == 'q' || key == 'Q' || key == 27) break;
    }

    camera.release();
    if (writer.isOpened()) writer.release();
    cv::destroyAllWindows();
    std::cout << "Surveillance stopped. Check logs/events.log for events.\n";
    return 0;
}
