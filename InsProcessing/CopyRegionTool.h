#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
#include <Windows.h>
#include <mutex>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
using namespace std;



#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



class CopyRegionTool:public InsVision2DBase  {

public:
	//[3]复制图像1的一部分至图2
	bool RunCopyRegion(cv::Mat& imageinput, cv::Mat& imagedestination,  int typeOutsideMask, int grayvaloutside, double offset_x, double offset_y);
	bool RunCopyRegion(cv::Mat& imageinput, cv::Mat& imagedestination, int typeOutsideMask, cv::Scalar coloroutside, double offset_x, double offset_y);
	bool RunCopyRegion(cv::Mat& imageinput,  int gray, cv::Mat &imagedestination,  int typeOutsideMask, int grayvaloutside, double offset_x, double offset_y);
	bool RunCopyRegion(cv::Mat& imageinput,  cv::Scalar color, cv::Mat &imagedestination, int typeOutsideMask, cv::Scalar coloroutside, double offset_x, double offset_y);



	//[4]复制图像1的一部分（无imagedestination版本）
	bool RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, int typeOutsideMask, int grayvaloutside);
	bool RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, int typeOutsideMask, cv::Scalar coloroutside);
	bool RunCutRegion(cv::Mat& imageinput,  int gray, cv::Mat &imageresult, int typeOutsideMask, int grayvaloutside);
	bool RunCutRegion(cv::Mat& imageinput,  cv::Scalar color, cv::Mat &imageresult, int typeOutsideMask, cv::Scalar coloroutside);


private:
	void grayimage_CopyRegion_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void grayimage_CopyRegion(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void grayimage_CopyRegion_16gray_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void grayimage_CopyRegion_16gray(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void colorimage_CopyRegion_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end);
	void colorimage_CopyRegion(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end);
	void grayval_CopyRegion_128(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void grayval_CopyRegion(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void grayval_CopyRegion_16gray_128(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);

	void grayval_CopyRegion_16gray(int gray, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void color_CopyRegion_128(cv::Scalar color, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end);
	void color_CopyRegion(cv::Scalar color, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, cv::Scalar coloroutside, int r_start, int r_end, int c_start, int c_end);

};


