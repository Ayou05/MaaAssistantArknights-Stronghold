add_executable(stronghold_ocr_probe main.cpp)
target_include_directories(stronghold_ocr_probe PRIVATE ${PROJECT_SOURCE_DIR}/src/MaaCore)
target_link_libraries(stronghold_ocr_probe PRIVATE MaaCore ${OpenCV_LIBS})
