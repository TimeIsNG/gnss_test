#include <iostream>
#include "tracking.h"


class Tracking {
public:
    Tracking();
    ~Tracking();

    void start();
    void stop();

private:
    void runTracking();

    std::thread tracking_thread_;
    std::atomic<bool> is_running_; // 原子类型的布尔变量，用于在多线程环境中安全地控制或共享状态
    std::mutex tracking_mutex_;
    std::condition_variable tracking_cv_;
};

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


int main() {

    Tracking tracking; // 创建 Tracking 对象

    tracking.start(); // 启动跟踪线程

    auto start_time = std::chrono::high_resolution_clock::now(); // 记录开始时间
    std::this_thread::sleep_for(std::chrono::seconds(1)); // 主线程休眠 2 秒
    tracking.stop(); // 停止跟踪线程
    auto end_time = std::chrono::high_resolution_clock::now(); // 记录结束时间
    std::chrono::duration<double> elapsed = end_time - start_time; // 计算运行时间

    std::cout << "Main thread is doing other work..." << std::endl;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds." << std::endl;

    return 0;
}