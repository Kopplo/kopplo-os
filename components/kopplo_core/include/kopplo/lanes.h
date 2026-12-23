// Work for many devices: one thing at a time for each of them, several of them side by side, and what a
// person asked for before the routine readings. A device that is slow or gone holds up nobody but itself.
// Any number of threads may take from it.
#pragma once
#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <mutex>
#include <set>
#include <string>

namespace kopplo {

template<class Job> class Lanes {
 public:
  explicit Lanes(size_t most) : most_(most) {}
  // false: too much is waiting already, and `job` is untouched.
  bool put(const std::string &lane, bool urgent, Job &&job) {
    {
      std::lock_guard<std::mutex> l(mu_);
      if (closed_ || waiting_.size() >= most_ + (urgent ? most_ / 2 : 0)) return false;
      auto at = waiting_.end();
      if (urgent) at = std::find_if(waiting_.begin(), waiting_.end(), [](const Item &i) { return !i.urgent; });
      waiting_.insert(at, Item{lane, urgent, std::move(job)});
    }
    ready_.notify_one();
    return true;
  }
  // Waits for something whose lane is free. After it, done() must follow.
  bool take(std::string &lane, Job &job, uint32_t ms) {
    std::unique_lock<std::mutex> l(mu_);
    auto next = waiting_.end();
    auto look = [&] {
      next = closed_ ? waiting_.end() : std::find_if(waiting_.begin(), waiting_.end(), [this](const Item &i) { return !busy_.count(i.lane); });
      return next != waiting_.end();
    };
    if (!ready_.wait_for(l, std::chrono::milliseconds(ms), look)) return false;
    lane = next->lane;
    job = std::move(next->job);
    waiting_.erase(next);
    busy_.insert(lane);
    return true;
  }
  void done(const std::string &lane) {
    { std::lock_guard<std::mutex> l(mu_); busy_.erase(lane); }
    ready_.notify_all();
  }
  // Gives out nothing more, and waits for what is on its way. false: something still is.
  bool close(uint32_t ms) {
    std::unique_lock<std::mutex> l(mu_);
    closed_ = true;
    return ready_.wait_for(l, std::chrono::milliseconds(ms), [this] { return busy_.empty(); });
  }
  size_t waiting() const { std::lock_guard<std::mutex> l(mu_); return waiting_.size(); }

 private:
  struct Item { std::string lane; bool urgent; Job job; };
  const size_t most_;
  mutable std::mutex mu_;
  std::condition_variable ready_;
  std::deque<Item> waiting_;
  std::set<std::string> busy_;
  bool closed_{false};
};

// "192.168.1.20:80" or "api.example.com": whatever takes one request at a time.
inline std::string lane_of(const std::string &url) {
  size_t from = url.find("://");
  from = from == std::string::npos ? 0 : from + 3;
  return url.substr(from, url.find_first_of("/?#", from) - from);
}

}  // namespace kopplo
