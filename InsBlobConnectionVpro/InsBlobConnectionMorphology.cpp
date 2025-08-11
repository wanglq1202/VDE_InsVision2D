#include "pch.h"
#include"InsBlobConnection.h"




//【1】水平腐蚀
bool InsBlobConnectionVPro::ErodeHori(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	erode(Image, Image, elementHori);
	return true;
}



//【2】竖直腐蚀
bool InsBlobConnectionVPro::ErodeVert(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	erode(Image, Image, elementVert);
	return true;
}



//【3】矩形腐蚀
bool InsBlobConnectionVPro::ErodeSquare(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	erode(Image, Image, elementSquare);
	return true;
}



//【4】水平膨胀
bool InsBlobConnectionVPro::DilateHori(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	dilate(Image, Image, elementHori);
	return true;
}



//【5】竖直膨胀
bool InsBlobConnectionVPro::DilateVert(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	dilate(Image, Image, elementVert);
	return true;
}



//【6】矩形膨胀
bool InsBlobConnectionVPro::DilateSquare(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	dilate(Image, Image, elementSquare);
	return true;
}



//【7】水平开运算
bool InsBlobConnectionVPro::OpenHori(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, cv::MORPH_OPEN, elementHori);
	return true;
}



//【8】竖直开运算
bool InsBlobConnectionVPro::OpenVert(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, cv::MORPH_OPEN, elementVert);
	return true;
}



//【9】矩形开运算
bool InsBlobConnectionVPro::OpenSquare(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, cv::MORPH_OPEN, elementSquare);
	return true;
}




//【10】水平闭运算
bool InsBlobConnectionVPro::CloseHori(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, cv::MORPH_CLOSE, elementHori);
	return true;
}



//【11】竖直闭运算
bool InsBlobConnectionVPro::CloseVert(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, cv::MORPH_CLOSE, elementVert);
	return true;
}



//【12】矩形闭运算
bool InsBlobConnectionVPro::CloseSquare(cv::Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, cv::MORPH_CLOSE, elementSquare);
	return true;
}





