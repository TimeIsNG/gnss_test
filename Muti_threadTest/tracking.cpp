//
// Created by djting on 30 五月 2025.
//

#include "tracking.h"
Tracking::Tracking() : is_running_(false) {}

Tracking::~Tracking() {
    stop();
}

void Tracking::start() {
    is_running_ = true;
    tracking_thread_ = std::thread(&Tracking::runTracking, this);
}

void Tracking::stop() {
    is_running_ = false; // 设置 is_running_ 为 false，通知跟踪线程停止运行
    tracking_cv_.notify_all(); // 唤醒跟踪线程，以便它可以检查 is_running_ 的状态并退出循环
    if (tracking_thread_.joinable()) { // 如果跟踪线程可加入，等待它完成
        tracking_thread_.join(); // 等待线程结束
    }
}

void Tracking::runTracking() {
    std::cout << "Tracking thread started." << std::endl;
    while (is_running_) {
        std::unique_lock<std::mutex> lock(tracking_mutex_); // 锁定互斥量，确保线程安全

        // 等待条件变量，直到 is_running_ 为 false 或超时
        tracking_cv_.wait_for(lock, std::chrono::milliseconds(100), [this] { return !is_running_; });
        std::cout << "Tracking..." << std::endl; // 模拟跟踪操作
    }
    std::cout << "Tracking thread stopped." << std::endl; // 输出跟踪线程停止的消息
}