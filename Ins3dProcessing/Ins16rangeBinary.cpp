#include"pch.h"
#include"Ins16rangeBinary.h"






bool Ins16rangeBinaryTool::run(cv::Mat& inputimage, cv::Mat& inputmaskimage, int lowThresh, int highThresh, int& pixelnums, double& pixelpercent) {
	pixelnums = 0;
	pixelpercent = 0.0;
	//
	if (inputimage.cols == 0 ||
		inputimage.rows == 0 ||
		inputimage.rows != inputmaskimage.rows ||
		inputimage.cols != inputmaskimage.cols ||
		inputimage.type() != CV_16UC1 ||
		inputmaskimage.type() != CV_8UC1) {
		//
		return false;
	}
	//
	int height = inputimage.rows;
	int width = inputimage.cols;
	//
	int rowstart, rowend, colstart, colend;
	if (this->flagMask == 0) {
		rowstart = 0;
		rowend = height - 1;
		colstart = 0;
		colend = width - 1;
		//
		int pixelsall = 0;
		for (int r = rowstart; r <= rowend; r++) {
			ushort* inputimagedata = inputimage.ptr<ushort>(r);
			uchar* inputmaskimagedata = inputmaskimage.ptr<uchar>(r);
			//
			for (int c = colstart; c <= colend; c++) {
				pixelsall++;
				if (inputmaskimagedata[c]!=0) {
					if (inputimagedata[c]>= lowThresh && inputimagedata[c] <= highThresh) {
						pixelnums++;
					}
				}
			}
		}
		//
		if (pixelsall>0) {
			pixelpercent = pixelnums/ pixelsall;
		}
		else {
			pixelnums = 0;
			pixelpercent = 0.0;
		}
	}
	else {
		rowstart = this->maskrect.y;
		rowend = this->maskrect.y + this->maskrect.height - 1;
		colstart = this->maskrect.x;
		colend = this->maskrect.x + this->maskrect.width - 1;
		//
		int pixelsall = 0;
		for (int r = rowstart; r <= rowend; r++) {
			ushort* inputimagedata = inputimage.ptr<ushort>(r);
			uchar* inputmaskimagedata = inputmaskimage.ptr<uchar>(r);
			//
			uchar* maskcutimagedata = this->ImageMaskCut.ptr<uchar>(r- this->maskrect.y);
			for (int c = colstart; c <= colend; c++) {
				pixelsall++;
				if (maskcutimagedata[c- (int)this->maskrect.x]!=0 && inputmaskimagedata[c] != 0) {
					if (inputimagedata[c] >= lowThresh && inputimagedata[c] <= highThresh) {
						pixelnums++;
					}
				}
			}
		}
	}
	//
	return true;
}






bool Ins16rangeBinaryTool::run(cv::Mat& inputimage, cv::Mat& inputmaskimage, int lowThresh, int highThresh, int& pixelnums, double& pixelpercent, cv::Mat& imagebinary) {
	pixelnums = 0;
	pixelpercent = 0.0;
	//
	if (inputimage.cols == 0 ||
		inputimage.rows == 0 ||
		inputimage.rows != inputmaskimage.rows ||
		inputimage.cols != inputmaskimage.cols ||
		inputimage.type() != CV_16UC1 ||
		inputmaskimage.type() != CV_8UC1) {
		//
		return false;
	}
	//
	int height = inputimage.rows;
	int width = inputimage.cols;
	//
	int rowstart, rowend, colstart, colend;
	if (this->flagMask == 0) {
		rowstart = 0;
		rowend = height - 1;
		colstart = 0;
		colend = width - 1;
		//
		imagebinary = cv::Mat(height,width,CV_8UC1, cv::Scalar(0));
		//
		int pixelsall = 0;
		for (int r = rowstart; r <= rowend; r++) {
			ushort* inputimagedata = inputimage.ptr<ushort>(r);
			uchar* inputmaskimagedata = inputmaskimage.ptr<uchar>(r);
			uchar* imagebinarydata = imagebinary.ptr<uchar>(r);
			//
			for (int c = colstart; c <= colend; c++) {
				pixelsall++;
				if (inputmaskimagedata[c] != 0) {
					if (inputimagedata[c] >= lowThresh && inputimagedata[c] <= highThresh) {
						imagebinarydata[c] = 255;
						pixelnums++;
					}
				}
			}
		}
		//
		if (pixelsall > 0) {
			pixelpercent = pixelnums / pixelsall;
		}
		else {
			pixelnums = 0;
			pixelpercent = 0.0;
		}
	}
	else {
		rowstart = this->maskrect.y;
		rowend = this->maskrect.y + this->maskrect.height - 1;
		colstart = this->maskrect.x;
		colend = this->maskrect.x + this->maskrect.width - 1;
		//
		imagebinary = cv::Mat(this->maskrect.height, this->maskrect.width, CV_8UC1, cv::Scalar(0));
		//
		int pixelsall = 0;
		for (int r = rowstart; r <= rowend; r++) {
			ushort* inputimagedata = inputimage.ptr<ushort>(r);
			uchar* inputmaskimagedata = inputmaskimage.ptr<uchar>(r);
			//
			uchar* maskcutimagedata = this->ImageMaskCut.ptr<uchar>(r - this->maskrect.y);
			uchar* imagebinarydata = imagebinary.ptr<uchar>(r - this->maskrect.y);
			//
			for (int c = colstart; c <= colend; c++) {
				pixelsall++;
				if (maskcutimagedata[c - (int)this->maskrect.x] != 0 && inputmaskimagedata[c] != 0) {
					if (inputimagedata[c] >= lowThresh && inputimagedata[c] <= highThresh) {
						imagebinarydata[c - (int)this->maskrect.x] = 255;
						pixelnums++;
					}
				}
			}
		}
	}
	//
	return true;
}

