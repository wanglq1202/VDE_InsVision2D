#include "pch.h"
#include"BlobTools.h"




//【1】水平腐蚀
bool InsBlob::ErodeHori(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	erode(Image, Image, elementHori);
	return true;
}



//【2】竖直腐蚀
bool InsBlob::ErodeVert(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	erode(Image, Image, elementVert);
	return true;
}



//【3】矩形腐蚀
bool InsBlob::ErodeSquare(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	erode(Image, Image, elementSquare);
	return true;
}



//【4】水平膨胀
bool InsBlob::DilateHori(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	dilate(Image, Image, elementHori);
	return true;
}



//【5】竖直膨胀
bool InsBlob::DilateVert(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	dilate(Image, Image, elementVert);
	return true;
}



//【6】矩形膨胀
bool InsBlob::DilateSquare(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	dilate(Image, Image, elementSquare);
	return true;
}



//【7】水平开运算
bool InsBlob::OpenHori(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, MORPH_OPEN, elementHori);
	return true;
}



//【8】竖直开运算
bool InsBlob::OpenVert(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, MORPH_OPEN, elementVert);
	return true;
}



//【9】矩形开运算
bool InsBlob::OpenSquare(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, MORPH_OPEN, elementSquare);
	return true;
}




//【10】水平闭运算
bool InsBlob::CloseHori(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, MORPH_CLOSE, elementHori);
	return true;
}



//【11】竖直闭运算
bool InsBlob::CloseVert(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, MORPH_CLOSE, elementVert);
	return true;
}



//【12】矩形闭运算
bool InsBlob::CloseSquare(Mat& Image) {
	//对ImageThresh进行判断
	if (Image.data == nullptr || Image.cols < 5 || Image.rows < 5) {
		return false;
	}
	//
	morphologyEx(Image, Image, MORPH_CLOSE, elementSquare);
	return true;
}





