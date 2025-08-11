#include"pch.h"
#include <mutex>
#include "InsUtinity.h"
//




//¡¾1¡¿¹«ÓÐÖ´ÐÐº¯Êý
//[1]»Ò¶ÈÍ¼Ïñ½ØÍ¼
bool InsUtinity::RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult,  cv::Rect rectangle,int  grayvaloutside) {
	if (imageinput.channels() != 1 || imageinput.cols==0 || imageinput.rows == 0) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	imageresult = cv::Mat(cv::Size(rectangle.width, rectangle.height), imageinput.type(), cv::Scalar(grayvaloutside));
	//
	cv::Rect rectangle_in_image;
	rectangle_in_image.x = min(max(0, rectangle.x), width-1);
	rectangle_in_image.y = min(max(0, rectangle.y),height-1);
	rectangle_in_image.width = min(max(0, rectangle.x + rectangle.width), width - 1) - rectangle_in_image.x;
	rectangle_in_image.height = min(max(0, rectangle.y + rectangle.height), height - 1) - rectangle_in_image.y;
	//
	if (rectangle_in_image.width>0 && rectangle_in_image.height>0) {
		imageinput(rectangle_in_image).copyTo(imageresult(cv::Rect(-min(0,rectangle.x), -min(0, rectangle.y), rectangle_in_image.width, rectangle_in_image.height)));
	}
	//
	return true;
}






//[2]16rangeÍ¼Ïñ½ØÍ¼
bool InsUtinity::RunCutRegion(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::Rect rectangle) {
	if (imageinput.channels() != 1 || imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	cv::Rect rectangle_in_image;
	rectangle_in_image.x = min(max(0, rectangle.x), width - 1);
	rectangle_in_image.y = min(max(0, rectangle.y), height - 1);
	rectangle_in_image.width = min(max(0, rectangle.x + rectangle.width), width - 1) - rectangle_in_image.x;
	rectangle_in_image.height = min(max(0, rectangle.y + rectangle.height), height - 1) - rectangle_in_image.y;
	//
	if (rectangle_in_image.width > 0 && rectangle_in_image.height > 0) {
		imageinputresult = imageinput(rectangle_in_image).clone();
		imagemaskresult = imagemask(rectangle_in_image).clone();
	}
	//
	return true;
}






//[2]²ÊÉ«Í¼Ïñ½ØÍ¼
bool InsUtinity::RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, cv::Rect rectangle, cv::Scalar coloroutside) {
	if (imageinput.channels() != 3 || imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	imageresult = cv::Mat(cv::Size(rectangle.width, rectangle.height), imageinput.type(), coloroutside);
	//
	cv::Rect rectangle_in_image;
	rectangle_in_image.x = min(max(0, rectangle.x), width - 1);
	rectangle_in_image.y = min(max(0, rectangle.y), height - 1);
	rectangle_in_image.width = min(max(0, rectangle.x + rectangle.width), width - 1) - rectangle_in_image.x;
	rectangle_in_image.height = min(max(0, rectangle.y + rectangle.height), height - 1) - rectangle_in_image.y;
	//
	if (rectangle_in_image.width > 0 && rectangle_in_image.height > 0) {
		imageinput(rectangle_in_image).copyTo(imageresult(cv::Rect(-min(0, rectangle.x), -min(0, rectangle.y), rectangle_in_image.width, rectangle_in_image.height)));
	}
	//
	return true;
}



//¡¾2¡¿¶àÂ·²ðÍ¼
bool InsUtinity::ImageSeparate(cv::Mat& ImageInput, int separatenums, vector<cv::Mat*>& ImagesOutput) {
	//ImagesOutput.clear();
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//Òì³£ÍË³ö
	if (width == 0 || height == 0 || height % separatenums != 0 || ImageInput.channels() != 1) {
		return false;
	}
	//
	int stride = ImageInput.step;
	for (int r = 0; r < height; r += separatenums) {
		for (int i = 0; i < separatenums; i++) {
			uchar* datainput = ImageInput.ptr<uchar>(r + i);
			uchar* dataoutput = ImagesOutput[i]->ptr<uchar>(r / separatenums);
			//
			memcpy(dataoutput, datainput, stride);


			//int c = 0;
			//for (; c < width-31; c+=32) {
			//	__m256i p1aL_input = _mm256_loadu_si256((__m256i *)(datainput+c));
			//	_mm256_storeu_si256((__m256i *)(dataoutput+c), p1aL_input);
			//}
			//for (; c < width ; c ++) {
			//	dataoutput[c] = datainput[c];
			//}
		}
	}
	return true;
}











////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////¡¾2¡¿Í¼ÏñÆ´½Ó

bool InsUtinity::ImageSplice_8(cv::Mat& ImageInput1, cv::Mat& ImageInput2, double x, double y, int grayval, cv::Mat& ImagesOutput) {
	if (ImageInput1.rows == 0 || ImageInput1.cols == 0 || ImageInput2.rows == 0 || ImageInput2.cols == 0 || ImageInput1.type() != CV_8UC1 || ImageInput2.type() != CV_8UC1) {
		return false;
	}
	//
	int height1 = ImageInput1.rows;
	int width1 = ImageInput1.cols;

	int height2 = ImageInput2.rows;
	int width2 = ImageInput2.cols;

	int int_x = round(x);
	int int_y = round(y);
	//
	int height;
	int width;
	int offsetx1 = 0;
	int offsety1 = 0;
	int offsetx2 = 0;
	int offsety2 = 0;
	if (int_y < 0) {
		height = max(height2, abs(int_y) + height1);
		//
		if (int_x < 0) {
			width = max(width2, abs(int_x) + width1);
			//
			offsetx1 = abs(int_x);
			offsety1 = abs(int_y);
			offsetx2 = 0;
			offsety2 = 0;
		}
		else {
			width = max(width1, int_x + width2);
			offsetx1 = 0;
			offsety1 = abs(int_y);
			offsetx2 = abs(int_x);
			offsety2 = 0;
		}
	}
	else {
		height = max(height1, int_y + height2);
		//
		if (int_x < 0) {
			width = max(width2, abs(int_x) + width1);
			offsetx1 = abs(int_x);
			offsety1 = 0;
			offsetx2 = 0;
			offsety2 = int_y;
		}
		else {
			width = max(width1, int_x + width2);
			offsetx1 = 0;
			offsety1 = 0;
			offsetx2 = int_x;
			offsety2 = int_y;
		}
	}
	//
	ImagesOutput = cv::Mat(height, width, CV_8UC1, min(max(grayval, 0), 255));
	//¿½±´Í¼1
	for (int r = 0; r < height1; r++) {
		uchar* datainput1 = ImageInput1.ptr<uchar>(r);
		uchar* dataoutput = ImagesOutput.ptr<uchar>(r + offsety1);
		for (int c = 0; c < width1; c++) {
			dataoutput[c + offsetx1] = datainput1[c];
		}
	}
	//¿½±´Í¼2
	for (int r = 0; r < height2; r++) {
		uchar* datainput2 = ImageInput2.ptr<uchar>(r);
		uchar* dataoutput = ImagesOutput.ptr<uchar>(r + offsety2);
		for (int c = 0; c < width2; c++) {
			dataoutput[c + offsetx2] = datainput2[c];
		}
	}
	//
	return true;
}






bool InsUtinity::ImageSplice_16(cv::Mat& ImageInput1, cv::Mat& ImageInput2, double x, double y, int grayval, cv::Mat& ImagesOutput) {
	if (ImageInput1.rows == 0 || ImageInput1.cols == 0 || ImageInput2.rows == 0 || ImageInput2.cols == 0 || ImageInput1.type() != CV_16UC1 || ImageInput2.type() != CV_16UC1) {
		return false;
	}
	//
	int height1 = ImageInput1.rows;
	int width1 = ImageInput1.cols;

	int height2 = ImageInput2.rows;
	int width2 = ImageInput2.cols;

	int int_x = round(x);
	int int_y = round(y);
	//
	int height;
	int width;
	int offsetx1 = 0;
	int offsety1 = 0;
	int offsetx2 = 0;
	int offsety2 = 0;
	if (int_y < 0) {
		height = max(height2, abs(int_y) + height1);
		//
		if (int_x < 0) {
			width = max(width2, abs(int_x) + width1);
			//
			offsetx1 = abs(int_x);
			offsety1 = abs(int_y);
			offsetx2 = 0;
			offsety2 = 0;
		}
		else {
			width = max(width1, int_x + width2);
			offsetx1 = 0;
			offsety1 = abs(int_y);
			offsetx2 = abs(int_x);
			offsety2 = 0;
		}
	}
	else {
		height = max(height1, int_y + height2);
		//
		if (int_x < 0) {
			width = max(width2, abs(int_x) + width1);
			offsetx1 = abs(int_x);
			offsety1 = 0;
			offsetx2 = 0;
			offsety2 = int_y;
		}
		else {
			width = max(width1, int_x + width2);
			offsetx1 = 0;
			offsety1 = 0;
			offsetx2 = int_x;
			offsety2 = int_y;
		}
	}
	//
	ImagesOutput = cv::Mat(height, width, CV_16UC1, min(max(grayval, 0), 65535));
	//¿½±´Í¼1
	for (int r = 0; r < height1; r++) {
		ushort* datainput1 = ImageInput1.ptr<ushort>(r);
		ushort* dataoutput = ImagesOutput.ptr<ushort>(r + offsety1);
		for (int c = 0; c < width1; c++) {
			dataoutput[c + offsetx1] = datainput1[c];
		}
	}
	//¿½±´Í¼2
	for (int r = 0; r < height2; r++) {
		ushort* datainput2 = ImageInput2.ptr<ushort>(r);
		ushort* dataoutput = ImagesOutput.ptr<ushort>(r + offsety2);
		for (int c = 0; c < width2; c++) {
			dataoutput[c + offsetx2] = datainput2[c];
		}
	}
	//
	return true;
}




bool InsUtinity::ImageSplice_24(cv::Mat& ImageInput1, cv::Mat& ImageInput2, double x, double y, int grayvalr, int grayvalg, int grayvalb, cv::Mat& ImagesOutput) {
	if (ImageInput1.rows == 0 || ImageInput1.cols == 0 || ImageInput2.rows == 0 || ImageInput2.cols == 0 || ImageInput1.type() != CV_8UC3 || ImageInput2.type() != CV_8UC3) {
		return false;
	}
	//
	int height1 = ImageInput1.rows;
	int width1 = ImageInput1.cols;

	int height2 = ImageInput2.rows;
	int width2 = ImageInput2.cols;

	int int_x = round(x);
	int int_y = round(y);
	//
	int height;
	int width;
	int offsetx1 = 0;
	int offsety1 = 0;
	int offsetx2 = 0;
	int offsety2 = 0;
	if (int_y < 0) {
		height = max(height2, abs(int_y) + height1);
		//
		if (int_x < 0) {
			width = max(width2, abs(int_x) + width1);
			//
			offsetx1 = abs(int_x);
			offsety1 = abs(int_y);
			offsetx2 = 0;
			offsety2 = 0;
		}
		else {
			width = max(width1, int_x + width2);
			offsetx1 = 0;
			offsety1 = abs(int_y);
			offsetx2 = abs(int_x);
			offsety2 = 0;
		}
	}
	else {
		height = max(height1, int_y + height2);
		//
		if (int_x < 0) {
			width = max(width2, abs(int_x) + width1);
			offsetx1 = abs(int_x);
			offsety1 = 0;
			offsetx2 = 0;
			offsety2 = int_y;
		}
		else {
			width = max(width1, int_x + width2);
			offsetx1 = 0;
			offsety1 = 0;
			offsetx2 = int_x;
			offsety2 = int_y;
		}
	}
	//
	grayvalr = min(max(grayvalr, 0), 255);
	grayvalg = min(max(grayvalr, 0), 255);
	grayvalb = min(max(grayvalr, 0), 255);
	ImagesOutput = cv::Mat(height, width, CV_8UC3, cv::Scalar(grayvalb, grayvalg, grayvalr));
	//¿½±´Í¼1
	for (int r = 0; r < height1; r++) {
		cv::Vec3b* datainput1 = ImageInput1.ptr<cv::Vec3b>(r);
		cv::Vec3b* dataoutput = ImagesOutput.ptr<cv::Vec3b>(r + offsety1);
		for (int c = 0; c < width1; c++) {
			dataoutput[c + offsetx1] = datainput1[c];
		}
	}
	//¿½±´Í¼2
	for (int r = 0; r < height2; r++) {
		cv::Vec3b* datainput2 = ImageInput2.ptr<cv::Vec3b>(r);
		cv::Vec3b* dataoutput = ImagesOutput.ptr<cv::Vec3b>(r + offsety2);
		for (int c = 0; c < width2; c++) {
			dataoutput[c + offsetx2] = datainput2[c];

		}
	}
	//
	return true;
}