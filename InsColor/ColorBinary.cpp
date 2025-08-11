#include"pch.h"
#include"ColorBinary.h"


bool ColorBinaryTool::Run(const cv::Mat & Image, cv::Mat & ImageResult, const vector<ccInsColorThresh>& ColorRanges) {
	//
	if (Image.rows == 0 || Image.cols == 0 || Image.channels() != 3 || ColorRanges.size() == 0) {
		return false;
	}
	if (flagMask!=0 && (this->maskrect.width == 0 || this->maskrect.height == 0)) {
		return false;
	}
	//
	int height = Image.rows;
	int width = Image.cols;
	int size = ColorRanges.size();
	//
	if (this->flagMask == 0) {
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = width;
		this->maskrect.height = height;
	}
	//
	ImageResult = cv::Mat(this->maskrect.height, this->maskrect.width,CV_8UC1, cv::Scalar(0));
	//
	int r_start = this->maskrect.y;
	int r_end = this->maskrect.y + this->maskrect.height;
	int c_start = this->maskrect.x;
	int c_end = this->maskrect.x + this->maskrect.width;
	//
	for (int r = r_start; r < r_end; r++) {
		const cv::Vec3b* datainputrgb = Image.ptr<cv::Vec3b>(r);
		uchar* dataoutput = ImageResult.ptr<uchar>(r - r_start);
		//
		for (int c = c_start; c < c_end; c++) {
			int r = datainputrgb[c][2];
			int g = datainputrgb[c][1];
			int b = datainputrgb[c][0];
			//
			for (int i = 0; i < size; i++) {
				if (r >= ColorRanges[i].RangeR_low && r <= ColorRanges[i].RangeR_high) {
					dataoutput[ c - c_start] = 255;
					break;
				}
				if (g >= ColorRanges[i].RangeG_low && g <= ColorRanges[i].RangeG_high) {
					dataoutput[c - c_start] = 255;
					break;
				}
				if (b >= ColorRanges[i].RangeB_low && b <= ColorRanges[i].RangeB_high) {
					dataoutput[c - c_start] = 255;
					break;
				}
			}
		}
	}
	//
	return true;
}