#include "detector.hpp"
#include "draw.hpp"
#include "video.hpp"
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <opencv2/imgcodecs.hpp>
using namespace std;
namespace fs = std::filesystem;

int main(int argc, char **argv) try {
  if (argc < 2 || argc > 3) {
    cerr << "用法: task1 输入视频 [输出.avi]，省略输出时打开预览窗口\n";
    return 1;
  }
  cv::setNumThreads(2);
  const cv::Mat ref = cv::imread(
      (fs::canonical("/proc/self/exe").parent_path() / "three.png").string(),
      cv::IMREAD_GRAYSCALE);

  if (ref.empty())
    throw runtime_error("无法读取 three.png");
  int red = 0, blue = 0, blank = 0, multi = 0;
  size_t peak = 0;
  // 视频模块负责读写，这里只描述每一帧的处理顺序。
  auto processFrame = [&](cv::Mat &frame) {
    const auto results = task1::detect(frame, ref);
    if (results.empty())
      ++blank;
    if (results.size() > 1)
      ++multi;
    peak = std::max(peak, results.size());
    for (const auto &result : results) {
      if (result.label == "red")
        ++red;
      if (result.label == "blue")
        ++blue;
      task1::drawResult(frame, result);
    }
  };
  int frames =
      task1::processVideo(argv[1], argc == 3 ? argv[2] : "", processFrame);
  cout << "frames=" << frames << " red_boxes=" << red << " blue_boxes=" << blue
       << " blank=" << blank << " multi=" << multi << " peak=" << peak << endl;
  return frames ? 0 : 1;
} catch (const exception &e) {
  cerr << e.what() << endl;
  return 1;
}
