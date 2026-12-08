#include "AsstCaller.h"
#include "Config/TaskData.h"
#include "Vision/RegionOCRer.h"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    if (argc != 4) {
        std::cerr << "usage: stronghold_ocr_probe RESOURCE_ROOT FRAME EXPECTED_NUMBER_OR_missing\n";
        return 2;
    }
    if (!AsstLoadResource(argv[1])) {
        std::cerr << "resource load failed\n";
        return 2;
    }
    auto image = cv::imread(argv[2]);
    if (image.empty() || image.cols * 9 != image.rows * 16) {
        std::cerr << "frame must be a readable 16:9 screenshot\n";
        return 2;
    }
    cv::resize(image, image, cv::Size(1280, 720));
    const auto task = asst::Task.get<asst::OcrTaskInfo>("StrongholdProtocol@ShopRefreshCostOcr");
    if (!task) {
        std::cerr << "refresh cost OCR task missing\n";
        return 2;
    }
    asst::RegionOCRer reader(image);
    reader.set_task_info(task);
    reader.set_use_raw(false);
    const auto result = reader.analyze();
    const auto actual = result ? result->text : "missing";
    std::cout << "refresh_cost=" << actual << " expected=" << argv[3] << '\n';
    return actual == argv[3] ? 0 : 1;
}
