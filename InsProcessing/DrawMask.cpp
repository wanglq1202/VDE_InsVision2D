#include"pch.h"
#include"DrawMask.h"




bool DrawMaskTool::Run(const cv::Mat& ImageInput, cv::Mat& ImageResult, int FillValue) {
	if (ImageInput.rows==0 || ImageInput.cols==0 || ImageInput.type() != CV_8UC1) {
		return false;
	}
	//
	ImageResult = ImageInput.clone();
	if (this->flagMask == 0) {
		return false;
	}
	//
	int r_start = this->maskrect.y;
	int r_end = this->maskrect.y + this->maskrect.height;
	int c_start = this->maskrect.x;
	int c_end = this->maskrect.x + this->maskrect.width;
	//
	for (int r = r_start; r < r_end; r++) {
		uchar* dataoutput = ImageResult.ptr<uchar>(r);
		uchar* datamask = this->ImageMaskCut.ptr<uchar>(r - r_start);
		//
		for (int c = c_start; c < c_end; c++) {
			if (datamask[c- c_start]!=0) {
				dataoutput[c] = FillValue;
			}
		}
	}
	//
	return true;
}



bool DrawMaskTool::Run(cv::Mat& ImageMask, int FillValue) {
	if (ImageMask.rows == 0 || ImageMask.cols == 0 || ImageMask.type() != CV_8UC1) {
		return false;
	}
	//
	if (this->flagMask == 0) {
		return false;
	}
	//
	int r_start = this->maskrect.y;
	int r_end = this->maskrect.y + this->maskrect.height;
	int c_start = this->maskrect.x;
	int c_end = this->maskrect.x + this->maskrect.width;
	//
	for (int r = r_start; r < r_end; r++) {
		uchar* dataoutput = ImageMask.ptr<uchar>(r);
		uchar* datamask = this->ImageMaskCut.ptr<uchar>(r - r_start);
		//
		for (int c = c_start; c < c_end; c++) {
			if (datamask[c - c_start] != 0) {
				dataoutput[c] = FillValue;
			}
		}
	}
	//
	return true;
}