#include"pch.h"
#include"IPOneImageTool.h"






bool IPOneImageTool::SetProcessing(vector<int>& Flags, vector<vector<double>>& Params) {
	//[1]
	this->ProcessingControlFlags.clear();
	this->ProcessingControlParameters.clear();
	//[2]
	if (Flags.size()!=Params.size()) {
		return false;
	}
	//[3]
	this->ProcessingControlFlags = Flags;
	this->ProcessingControlParameters= Params;
	return true;
}






bool IPOneImageTool::Run() {
	//[1]
	if (this->ProcessingControlFlags.size()<=0) {
		return false;
	}
	if (this->ImageInput.cols<1 || this->ImageInput.rows < 1) {
		return false;
	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		this->ImageMaskCut = cv::Mat::ones(ImageInput.size(), ImageInput.type());
		this->maskrect = cv::Rect(0, 0, ImageInput.cols, ImageInput.rows);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
	}
	//[2]
	cv::Mat element;
	cv::Mat kernal_MN;
	cv::Mat imageinput = this->ImageInput(this->maskrect.Trans()).clone() , imageresult;
	vector<double>::iterator iter;
	//
	for (int i = 0; i < this->ProcessingControlFlags.size(); i++) {
		int sizeMN;
		switch (this->ProcessingControlFlags[i]) 
		{
		case 0:
			//【0】高斯滤波
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size()!=4) {
				return false;
			}
			//[2]执行当前操作
			this->ImageGaussianFilterTool(imageinput, imageresult, (int)this->ProcessingControlParameters[i][0], (int)this->ProcessingControlParameters[i][1],
				this->ProcessingControlParameters[i][2], this->ProcessingControlParameters[i][3]);
			break;
		case 1:
			//【1】中值滤波
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 1) {
				return false;
			}
			if (imageinput.channels()!=1) {
				return false;
			}
			if (imageinput.depth() != CV_8U) {
				return false;
			}
			//[2]执行当前操作
			this->ImageMedianFilterTool(imageinput, imageresult, (int)this->ProcessingControlParameters[i][0]);
			break;
		case 2:
			//【2】下采样
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImagePryDownTool(imageinput, imageresult, (int)this->ProcessingControlParameters[i][0]);
			break;
		case 3:
			//【3】上采样
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImagePryUpTool(imageinput, imageresult, (int)this->ProcessingControlParameters[i][0]);
			break;
		case 4:
			//【4】翻转
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageFlipTool(imageinput, imageresult, (int)this->ProcessingControlParameters[i][0]);
			break;
		case 5:
			//【5】加减乘常数
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 2) {
				return false;
			}
			//[2]执行当前操作
			this->ImageAddweightTool(imageinput, imageresult, this->ProcessingControlParameters[i][0], (int)this->ProcessingControlParameters[i][1]);
			break;
		case 6:
			//【6】反转
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 0) {
				return false;
			}
			if (imageinput.depth() != CV_8U) {
				return false;
			}
			//[2]执行当前操作
			this->ImageInvertTool(imageinput, imageresult);
			break;
		case 7:
			//【7】腐蚀
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 3) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageErodeTool(imageinput, imageresult,
				                (int)this->ProcessingControlParameters[i][0],
				                (int)this->ProcessingControlParameters[i][1],
			                    (int)this->ProcessingControlParameters[i][2]);
			break;
		case 8:
			//【8】膨胀
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 3) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageDilateTool(imageinput, imageresult,
				(int)this->ProcessingControlParameters[i][0],
				(int)this->ProcessingControlParameters[i][1],
				(int)this->ProcessingControlParameters[i][2]);
			break;
		case 9:
			//【9】开运算
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 3) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageOpenTool(imageinput, imageresult,
				(int)this->ProcessingControlParameters[i][0],
				(int)this->ProcessingControlParameters[i][1],
				(int)this->ProcessingControlParameters[i][2]);
			break;
		case 10:
			//【10】闭运算
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 3) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageCloseTool(imageinput, imageresult,
				(int)this->ProcessingControlParameters[i][0],
				(int)this->ProcessingControlParameters[i][1],
				(int)this->ProcessingControlParameters[i][2]);
			break;
		case 11:
			//【11】图像旋转
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageRotateTool(imageinput, imageresult, int(this->ProcessingControlParameters[i][0]));
			break;
		case 12:
			//【12】canny
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 4) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->EdgeTool_Canny(imageinput, imageresult, int(this->ProcessingControlParameters[i][0])
			                	, int(this->ProcessingControlParameters[i][1])
			                	, this->ProcessingControlParameters[i][2]
			                    , this->ProcessingControlParameters[i][3]);
			break;
		case 13:
			//【13】拉普拉斯
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 1) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->EdgeTool_Laplacian(imageinput, imageresult, int(this->ProcessingControlParameters[i][0]));
			break;
		case 14:
			//【14】sobel
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 0) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->EdgeTool_Sobel(imageinput, imageresult);
			break;
		case 15:
			//【15】均衡化
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 2) {
				return false;
			}
			if (imageinput.channels() != 1) {
				return false;
			}
			//[2]执行当前操作
			this->ImageNormalize(imageinput, imageresult, this->ProcessingControlParameters[i][0], this->ProcessingControlParameters[i][1]);
			break;
		case 16:
			//【16】pixelmap
			if (imageinput.depth() == CV_16U) {
				if (this->ProcessingControlParameters[i].size()!=65536) {
					return false;
				}
				vector<int> map;
				for (int j = 0; j < this->ProcessingControlParameters[i].size();j++) {
					map.push_back(this->ProcessingControlParameters[i][j]);
				}
				this->PixelMapTool_16(imageinput, imageresult, map);
			}
			else if (imageinput.depth() == CV_8U) {
				if (this->ProcessingControlParameters[i].size() != 256) {
					return false;
				}
				vector<int> map;
				for (int j = 0; j < this->ProcessingControlParameters[i].size(); j++) {
					map.push_back(this->ProcessingControlParameters[i][j]);
				}
				this->PixelMapTool(imageinput, imageresult, map);
			}
			else {
				return false;
			}
			break;
		case 17:
			//【17】m*n卷积
			if (this->ProcessingControlParameters[i].size()<3 || 
				this->ProcessingControlParameters[i].size() != (int)this->ProcessingControlParameters[i][0]* (int)this->ProcessingControlParameters[i][1]+2) {
				return false;
			}
		    iter = this->ProcessingControlParameters[i].begin() + 2;
			kernal_MN = cv::Mat((int)this->ProcessingControlParameters[i][0],(int)this->ProcessingControlParameters[i][1],CV_32FC1);
			//
			sizeMN = kernal_MN.rows*kernal_MN.cols;
			//
			for (int r = 0; r < kernal_MN.rows;r++) {
				for (int c = 0; c < kernal_MN.cols;c++) {
					kernal_MN.at<float>(r, c) = 1.*(*iter)/ sizeMN;
					iter++;
				}
			}
			this->ImageMNConvTool(imageinput, imageresult, kernal_MN);
			break;
		case 18:
			//【18】缩放至指定大小
		    //[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 2) {
				return false;
			}
			//[2]执行当前操作
			this->ImageResize(imageinput, imageresult, int(this->ProcessingControlParameters[i][0]),int(this->ProcessingControlParameters[i][1]));
			break;
		case 19:
			//【19】彩色图像加减乘系数
			//[1]退出条件
			if (this->ProcessingControlParameters[i].size() != 6 || imageinput.channels()!=3) {
				return false;
			}
			//[2]执行当前操作
			this->ImageAddweightColorTool(imageinput, imageresult, this->ProcessingControlParameters[i][0], this->ProcessingControlParameters[i][1], 
				this->ProcessingControlParameters[i][2], this->ProcessingControlParameters[i][3], 
				this->ProcessingControlParameters[i][4], this->ProcessingControlParameters[i][5]);
			break;
		default:
			break;
		}

		//
		imageinput = imageresult.clone();

	}

	//【如果不是矩形区域】
	//if (IfMatHaveElement(this->ImageMask_cut, 0)) {
	//	this->intersection(imageresult, this->ImageMask_cut);
	//}
	
	//[3]
	this->ImageResult = imageresult;


	return true;

}



////////////////////////////////////////////////////////////////////////////////////////////////////////【原版本算子】


bool IPOneImageTool::ImageGaussianFilterTool(cv::Mat& imageinput, cv::Mat& imageresult,int ksizex,int ksizey, double sigmaX, double sigmaY) {
	if (ksizex <1 || ksizey<1) {
		return false;
	}
	if (ksizex % 2 == 0) {
		ksizex += 1;
	}
	if (ksizey % 2 == 0) {
		ksizey += 1;
	}
	cv::GaussianBlur(imageinput, imageresult, cv::Size(ksizex,ksizey), sigmaX, sigmaY);
	return true;
}




bool IPOneImageTool::ImageMedianFilterTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksize) {
	if (ksize<=0) {
		return false;
	}
	if (ksize % 2 == 0) {
		ksize += 1;
	}
	cv::medianBlur(imageinput, imageresult, ksize);
	return true;
}




bool IPOneImageTool::ImagePryDownTool(cv::Mat& imageinput, cv::Mat& imageresult, int sample) {
	if (sample <= 0)
		sample = 1;
	cv::pyrDown(imageinput, imageresult, cv::Size(imageinput.cols / 2, imageinput.rows / 2));
	for (int i = 1; i < sample; ++i)
	{
		cv::pyrDown(imageresult, imageresult, cv::Size(imageresult.cols / 2, imageresult.rows / 2));
	}
	return true;
}




bool IPOneImageTool::ImagePryUpTool(cv::Mat& imageinput, cv::Mat& imageresult, int sample) {
	if (sample <= 0)
		sample = 1;
	cv::pyrUp(imageinput, imageresult, cv::Size(imageinput.cols * 2, imageinput.rows * 2));
	for (int i = 1; i < sample; ++i)
	{
		cv::pyrUp(imageresult, imageresult, cv::Size(imageresult.cols * 2, imageresult.rows * 2));
	}
	return true;
}




// <0 左右上下颠倒； 0 上下颠倒；>0 左右颠倒
bool IPOneImageTool::ImageFlipTool(cv::Mat& imageinput, cv::Mat& imageresult, int flipCode) {
	cv::flip(imageinput, imageresult, flipCode);
	return true;
}





bool IPOneImageTool::ImageInvertTool(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.size()!= imageresult.size() || imageinput.type() != imageresult.type()) {
		imageresult = cv::Mat::zeros(imageinput.size(), imageinput.type());
	}
	if (imageinput.channels()==1) {
		for (int r = 0; r < imageinput.rows;r++) {
			const uchar* imageinputData = imageinput.ptr<uchar>(r);
			uchar* imageresultData = imageresult.ptr<uchar>(r);
			for (int c = 0; c < imageinput.cols; c++) {
				imageresultData[c] = 255 - imageinputData[c];
			}
		}
		return true;
	}
	else if(imageinput.channels() == 3){
		for (int r = 0; r < imageinput.rows; r++) {
			for (int c = 0; c < imageinput.cols; c++) {
				imageresult.at<cv::Vec3b>(r, c)[0] = 255 - imageinput.at<cv::Vec3b>(r, c)[0];
				imageresult.at<cv::Vec3b>(r, c)[1] = 255 - imageinput.at<cv::Vec3b>(r, c)[1];
				imageresult.at<cv::Vec3b>(r, c)[2] = 255 - imageinput.at<cv::Vec3b>(r, c)[2];
			}
		}
		return true;
	}
	return false;
}



bool IPOneImageTool::ImageAddweightTool(cv::Mat& imageinput, cv::Mat& imageresult, double coefficient,int constant) {
	addWeighted(imageinput, 0, imageinput, coefficient, constant, imageresult);
	return true;
}





//shape:矩形：MORPH_RECT;交叉形：MORPH_CROSS;椭圆形：MORPH_ELLIPSE;
bool IPOneImageTool::ImageErodeTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape) {
	if (shape<0) {
		shape = cv::MORPH_RECT;
	}
	else if (shape==0) {
		shape = cv::MORPH_CROSS;
	}
	else {
		shape = cv::MORPH_ELLIPSE;
	}
	if (ksizex <1) {
		ksizex = 1;
	}
	if (ksizey < 1) {
		ksizey = 1;
	}
	cv::Mat element = getStructuringElement(shape, cv::Size(ksizex,ksizey),cv::Point(-1,-1));
	erode(imageinput, imageresult, element);
	return true;
}




bool IPOneImageTool::ImageDilateTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape) {
	if (shape < 0) {
		shape = cv::MORPH_RECT;
	}
	else if (shape == 0) {
		shape = cv::MORPH_CROSS;
	}
	else {
		shape = cv::MORPH_ELLIPSE;
	}
	if (ksizex < 1) {
		ksizex = 1;
	}
	if (ksizey < 1) {
		ksizey = 1;
	}
	cv::Mat element = getStructuringElement(shape, cv::Size(ksizex, ksizey), cv::Point(-1, -1));
	dilate(imageinput, imageresult, element);
	return true;
}




bool IPOneImageTool::ImageOpenTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape) {
	if (shape < 0) {
		shape = cv::MORPH_RECT;
	}
	else if (shape == 0) {
		shape = cv::MORPH_CROSS;
	}
	else {
		shape = cv::MORPH_ELLIPSE;
	}
	if (ksizex < 1) {
		ksizex = 1;
	}
	if (ksizey < 1) {
		ksizey = 1;
	}
	cv::Mat element = getStructuringElement(shape, cv::Size(ksizex, ksizey), cv::Point(-1, -1));
	morphologyEx(imageinput, imageresult, cv::MORPH_OPEN, element);
	return true;
}





bool IPOneImageTool::ImageCloseTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape) {
	if (shape < 0) {
		shape = cv::MORPH_RECT;
	}
	else if (shape == 0) {
		shape = cv::MORPH_CROSS;
	}
	else {
		shape = cv::MORPH_ELLIPSE;
	}
	if (ksizex < 1) {
		ksizex = 1;
	}
	if (ksizey < 1) {
		ksizey = 1;
	}
	cv::Mat element = getStructuringElement(shape, cv::Size(ksizex, ksizey), cv::Point(-1, -1));
	morphologyEx(imageinput, imageresult, cv::MORPH_CLOSE, element);
	return true;
}



//
bool IPOneImageTool::ImageMNConvTool(cv::Mat& imageinput, cv::Mat& imageresult, const cv::Mat &kernel) {
	cv::filter2D(imageinput, imageresult, imageinput.depth(),kernel);
	return true;
}




//仅支持90/180/270度旋转
//rotateCode:ROTATE_180,ROTATE_90_CLOCKWISE，ROTATE_90_COUNTERCLOCKWISE
bool IPOneImageTool::ImageRotateTool(cv::Mat& imageinput, cv::Mat& imageresult, int rotateCode) {
	if (rotateCode < 0) {
		rotateCode = cv::ROTATE_180;

	}
	else if (rotateCode == 0) {
		rotateCode = cv::ROTATE_90_CLOCKWISE;
	}
	else {
		rotateCode = cv::ROTATE_90_COUNTERCLOCKWISE;
	}
	cv::rotate(imageinput, imageresult,rotateCode);
	return true;
}






bool IPOneImageTool::EdgeTool_Canny(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex,int ksizey, double LowThreshold, double HighhThreshold) {
	//先用均值滤波器进行平滑去噪
	blur(imageinput, imageresult, cv::Size(ksizex, ksizey));
	Canny(imageresult, imageresult, LowThreshold, HighhThreshold);
	return true;
}



bool IPOneImageTool::EdgeTool_Laplacian(cv::Mat& imageinput, cv::Mat& imageresult, int ksize) {
	//
	if (ksize<=1) {
		ksize = 1;
	}
	else if (ksize%2==0) {
		ksize += 1;
	}
	//
	if (imageinput.channels() == 1) {
		cv::Mat imagefilter1;
		cv::GaussianBlur(imageinput, imagefilter1, cv::Size(3, 3), 0, 0, cv::BORDER_DEFAULT);//高斯滤波消除噪声
		cv::Mat imagefilter;
		Laplacian(imagefilter1, imagefilter, CV_16S,ksize, 1, 0);//ksize必须正奇数
		convertScaleAbs(imagefilter, imagefilter);
		cv::normalize(imagefilter, imagefilter, 255, 0, cv::NORM_MINMAX);
		imagefilter.convertTo(imageresult, CV_8U);
		return true;
	}
	else if (imageinput.channels() == 3) {
		cv::Mat gray_image;
		cvtColor(imageinput, gray_image, cv::COLOR_RGB2GRAY);
		cv::Mat imagefilter1;
		cv::GaussianBlur(gray_image, imagefilter1, cv::Size(3, 3), 0, 0, cv::BORDER_DEFAULT);//高斯滤波消除噪声
		cv::Mat imagefilter;
		cv::Laplacian(imagefilter1, imagefilter, CV_16S,ksize, 1, 0); //ksize必须正奇数
		convertScaleAbs(imagefilter, imagefilter);
		cv::normalize(imagefilter, imagefilter, 255, 0, cv::NORM_MINMAX);
		imagefilter.convertTo(imageresult, CV_8U);
		return true;
	}
	return false;
}



bool IPOneImageTool::EdgeTool_Sobel(cv::Mat& imageinput, cv::Mat& imageresult) {
	if (imageinput.channels() == 1) {
		cv::Mat Scharr_x, Scharr_y;
		Scharr(imageinput, Scharr_x, CV_16S, 1, 0, 1, 0, cv::BORDER_DEFAULT);//求x方向梯度
		convertScaleAbs(Scharr_x, Scharr_x);//计算绝对值，并将结果转换成8位
		Sobel(imageinput, Scharr_y, CV_16S, 0, 1, 1, 0, cv::BORDER_DEFAULT);//求y方向梯度
		convertScaleAbs(Scharr_y, Scharr_y);//计算绝对值，并将结果转换成8位
		addWeighted(Scharr_x, 0.5, Scharr_y, 0.5, 0, imageresult);
		return true;
	}
	else if (imageinput.channels() == 3) {
		cv::Mat gray_image;
		cvtColor(imageinput, gray_image, cv::COLOR_RGB2GRAY);
		cv::Mat Scharr_x, Scharr_y;
		Scharr(gray_image, Scharr_x, CV_16S, 1, 0, 1, 0, cv::BORDER_DEFAULT);//求x方向梯度
		convertScaleAbs(Scharr_x, Scharr_x);//计算绝对值，并将结果转换成8位
		Sobel(gray_image, Scharr_y, CV_16S, 0, 1, 1, 0, cv::BORDER_DEFAULT);//求y方向梯度
		convertScaleAbs(Scharr_y, Scharr_y);//计算绝对值，并将结果转换成8位
		addWeighted(Scharr_x, 0.5, Scharr_y, 0.5, 0, imageresult);
		return true;
	}
	return false;
}



//或者图形掩膜内的灰度分布
bool IPOneImageTool::PixelMapTool(cv::Mat& imageinput, cv::Mat& imageresult, vector<int> Map) {
	if (Map.size() != 256) {
		return false;
	}
	//
	imageresult = cv::Mat::zeros(imageinput.size(), imageinput.type());
	if (imageinput.channels() == 1) {
		for (int r = 0; r < imageinput.rows; r++) {
			for (int c = 0; c < imageinput.cols; c++) {
				imageresult.at<uchar>(r, c) = min(max(int(Map[imageinput.at<uchar>(r, c)]), 0), 255);
			}
		}
		return true;
	}
	else if (imageinput.channels() == 3) {
		for (int r = 0; r < imageinput.rows; r++) {
			for (int c = 0; c < imageinput.cols; c++) {
				imageresult.at<cv::Vec3b>(r, c)[0] = min(max(int(Map[imageinput.at<cv::Vec3b>(r, c)[0]]), 0), 255);
				imageresult.at<cv::Vec3b>(r, c)[1] = min(max(int(Map[imageinput.at<cv::Vec3b>(r, c)[1]]), 0), 255);
				imageresult.at<cv::Vec3b>(r, c)[2] = min(max(int(Map[imageinput.at<cv::Vec3b>(r, c)[2]]), 0), 255);
			}
		}
		return true;
	}
	return false;
}



bool IPOneImageTool::PixelMapTool_16(cv::Mat& imageinput, cv::Mat& imageresult, vector<int> Map) {
	if (Map.size() != 65536) {
		return false;
	}
	//
	imageresult = cv::Mat::zeros(imageinput.size(), imageinput.type());
	if (imageinput.channels() == 1) {
		for (int r = 0; r < imageinput.rows; r++) {
			for (int c = 0; c < imageinput.cols; c++) {
				imageresult.at<ushort>(r, c) = min(max(int(Map[imageinput.at<ushort>(r, c)]), 0), 65535);
			}
		}
		return true;
	}
	return false;
}



bool IPOneImageTool::ImageResize(cv::Mat& imageinput, cv::Mat& imageresult, int width,int height) {
	if (width<1 || height<1) {
		return false;
	}
	cv::resize(imageinput,imageresult,cv::Size(width,height),0,0, cv::INTER_CUBIC);
	return true;
}



bool IPOneImageTool::ImageNormalize(cv::Mat& imageinput, cv::Mat& imageresult, int Rangelow, int Rangehigh) {
	if (Rangelow> Rangehigh || Rangelow<0) {
		return false;
	}
	cv::normalize(imageinput, imageresult, Rangelow, Rangehigh, cv::NORM_MINMAX, CV_8U);
	return true;
}





bool IPOneImageTool::intersection(cv::Mat &input, cv::Mat &mask, cv::Mat &result) {
	//【1】
	//if (input.size()!= mask.size()) {
	//	return false;
 //   }
	//result = cv::Mat::zeros(input.size(), input.type());
	////
	//cv::Rect rect = boundingRect(mask);
	////
	//for (int r = rect.y; r < rect.y+ rect.height;r++) {
	//	uchar* maskData = mask.ptr<uchar>(r);
	//	for (int c = rect.x;c < rect.x+ rect.width; c++) {
	//		if (maskData[c] != 0) {
	//			result.at<uchar>(r, c) = input.at<uchar>(r, c);
	//		}
	//	}
	//}

	//【2】
	if (input.size() != mask.size()) {
		return false;
	}
	result = cv::Mat::zeros(input.size(), input.type());
	for (int r = 0; r < mask.rows; r++) {
		uchar* maskData = mask.ptr<uchar>(r);
		for (int c = 0; c < mask.cols; c++) {
			if (maskData[c] != 0) {
				result.at<uchar>(r, c) = input.at<uchar>(r, c);
			}
		}
	}

	return true;
}



bool IPOneImageTool::intersection(cv::Mat &input, cv::Mat &mask) {
	if (input.size() != mask.size()) {
		return false;
	}
	for (int r = 0; r < mask.rows; r++) {
		uchar* maskData = mask.ptr<uchar>(r);
		for (int c = 0; c < mask.cols; c++) {
			if (maskData[c] == 0) {
				input.at<uchar>(r, c) = 0;
			}
		}
	}

	return true;
}



bool IPOneImageTool::ImageAddweightColorTool(cv::Mat& imageinput, cv::Mat& imageresult, double coefficient_R, int constant_R, double coefficient_G, int constant_G, double coefficient_B, int constant_B) {
	if (imageinput.channels()!=3) {
		return false;
	}
	imageresult = cv::Mat(imageinput.size(), imageinput.type());
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	for (int r = 0; r < height;r++) {
		cv::Vec3b* imageinput_data = imageinput.ptr<cv::Vec3b>(r);
		cv::Vec3b* imageresult_data = imageresult.ptr<cv::Vec3b>(r);
		for (int c = 0; c < width; c++) {
			imageresult_data[c][0] = min(max(int(imageinput_data[c][0] * coefficient_B + constant_B),0),255);
			imageresult_data[c][1] = min(max(int(imageinput_data[c][1] * coefficient_G + constant_G), 0), 255);
			imageresult_data[c][2] = min(max(int(imageinput_data[c][2] * coefficient_R + constant_R), 0), 255);
		}
	}

	return true;
}

