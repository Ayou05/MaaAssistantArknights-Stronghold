#pragma once

namespace cv
{
class Mat;
}

namespace asst
{
struct Rect;

namespace stronghold
{
// badge 是 BGR 截图中的等阶标记区域。无法确认字形和字色时返回 0。
int match_tier_badge(const cv::Mat& image, const Rect& badge);
int match_terminal_tier_badge(const cv::Mat& image, const Rect& badge);
// 乌萨斯条幅的白色 I/II/III 只按笔画确认；更高阶尚无足够实图，返回 0。
int match_ursus_tier_badge(const cv::Mat& image, const Rect& badge);
}
}
