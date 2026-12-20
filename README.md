# RM2027 自瞄组任务一 · 录像识别

需要 C++17、CMake 3.16+ 和 OpenCV 4（含 highgui、videoio）。在 Ubuntu 26.04.1、G++ 15.2、OpenCV 4.10 测试。项目目录内执行：

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
make -C build -j2
./build/task1 "$HOME/桌面/自瞄组/测试视频/blue3_near_flipV.avi"
./build/task1 "$HOME/桌面/自瞄组/测试视频/red3_near_flipV.avi"
```

编译产物为 build/task1。配置时会将 three.png 放入 build，移动可执行程序时请一并携带。空格暂停，再按空格继续，q 或 Esc 退出。可替换为其他 640×640 录像路径。

要导出带标注的视频，在视频路径后追加一个尚不存在的 AVI 文件名，例如：

```bash
./build/task1 "$HOME/桌面/自瞄组/测试视频/red3_near_flipV.avi" result.avi
```

## 识别流程

1. 用绿色通道提取明亮区域。每帧检查多个阈值，兼顾不同区域的曝光差异。
2. 从细长轮廓的旋转矩形估计灯条上下端点。比较周围区域的红蓝通道均值，减少白色过曝灯芯对颜色的影响。
程序还会检查数字轮廓，在数字中段重新分割亮区，减少灯条与底部反光粘连导致的漏框。仅使用当前帧，不沿用上一帧的框。

3. 根据两灯高度、间距、高差和颜色筛选组合。正视宽高比约为 13.5/5.6，侧视时投影宽度会缩短。
4. 将中间数字轮廓缩放到 36×56，与示意图裁出的 3 模板比较。每轮按评分排序，过滤与已选框重叠超过较小外接矩形面积 35% 的候选。对每个保留结果用绿色空心四边形连接左上、右上、右下、左下四个端点，并标注 red 或 blue。

## 限制

仅处理录像。没有合适候选时不画框，每帧可显示零个或多个结果，没有固定数量上限。高度重叠的两块可能被合并。严重侧转、遮挡、画面裁切、反光及快速运动可能导致漏框或跳框。模板只针对示例中的数字样式。frames 是总帧数，red_boxes 和 blue_boxes 是累计框数，blank 是无框帧数，multi 是至少两个框的帧数，peak 是单帧最多框数，无逐帧人工真值时不能推算准确率。

## 多文件结构与修改入口

| 文件 | 负责的内容 |
|---|---|
| src/main.cpp | 命令行参数、模板加载、每帧处理顺序、统计结果 |
| include/detector.hpp | Result 数据结构和 detect 函数声明 |
| src/detector.cpp | 灯条提取、数字模板匹配、颜色判断和候选筛选 |
| include/draw.hpp、src/draw.cpp | drawResult 的声明和实现，修改边框颜色、线宽和文字位置 |
| include/video.hpp、src/video.cpp | processVideo 的声明和实现，负责读帧、预览、按键和导出 |
| three.png | 数字模板，CMake 配置时复制到构建目录 |

建议从 main.cpp 的 processFrame 看起。processVideo 每读到一帧就调用它，detect 读取原图并返回 std::vector<Result>，主程序逐个调用 drawResult，后者 通过 cv::Mat& 在原图上画框，最后由视频模块显示或保存。

修改已有代码后运行 `make -C build` 即可。新增 .cpp 时把路径写入 CMakeLists.txt 的 add_executable，再运行 `cmake -B build` 和 `make -C build`。请用 CMake 构建整个项目，单独编译 main.cpp 会缺少其他模块的实现。
