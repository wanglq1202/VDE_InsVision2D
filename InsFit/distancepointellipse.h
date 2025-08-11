#pragma once
#include"pch.h"
#include<opencv2/opencv.hpp>
#include<opencv2/highgui.hpp>
#include <vector>
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
using namespace std;



float DistancePointEllipse2D(float x, float y, InsEllipse ellipse);