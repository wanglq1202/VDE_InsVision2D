#pragma once
#include"IDTool.h"


//计算两个匹配框的重叠面积，用于筛选结果重叠度
float TM_GetOverlapRectangleArea(cv::Point2f C1, int W1, int H1, float A1, cv::Point2f C2, int W2, int H2, float A2);
