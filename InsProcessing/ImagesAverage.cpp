#include"pch.h"
#include"ImagesAverage.h"



ImagesAverageTool::ImagesAverageTool() {
	this->Inputheight = 0;
	this->Inputwidth = 0;
	this->InputImagetype = 0;
	//
	this->InputImagesnum = 0;
	//
	this->ImageAverage = cv::Mat(0,0,CV_8UC1);
	this->ImageStandartDeviation = cv::Mat(0, 0, CV_8UC1);
	this->ImageAdd = cv::Mat(0, 0, CV_8UC1);
	this->ImageValidCount = cv::Mat(0, 0, CV_8UC1);
	this->ImageMaskOut = cv::Mat(0, 0, CV_8UC1);
}


void ImagesAverageTool::ClearImages() {
	this->Inputheight = 0;
	this->Inputwidth = 0;
	this->InputImagetype = 0;
	//
	this->InputImagesnum = 0;
	//
	this->ImageAverage = cv::Mat(0, 0, CV_8UC1);
	this->ImageStandartDeviation = cv::Mat(0, 0, CV_8UC1);
	this->ImageAdd = cv::Mat(0, 0, CV_8UC1);
	this->ImageValidCount = cv::Mat(0, 0, CV_8UC1);
	this->ImageMaskOut = cv::Mat(0, 0, CV_8UC1);
}



/////////////////////////////////////////////////////////////////////////////////////////////////8grey/16grey
#include <omp.h>

bool ImagesAverageTool::Run() {
	if (this->InputImagesnum<1 || this->Inputheight == 0 || this->Inputwidth == 0) {
		this->ImageAverage = cv::Mat(0,0, CV_8UC1);
		return false;
	}
	//
	if (this->InputImagetype == CV_8UC1) {
		if (this->InputImagesnum == 1) {
			this->ImageAverage = this->ImageAdd.clone();
		}
		else {
omp_set_num_threads(4);
#pragma omp parallel for
			for (int r = 0; r < this->Inputheight; r++) {
				for (int c = 0; c < this->Inputwidth; c++) {
					double sum = 1.0* this->ImageAdd.at<uchar>(r, c) + 1.0*(this->InputImagesnum - 1)*this->ImageAverage.at<uchar>(r, c);
					this->ImageAverage.at<uchar>(r, c) = sum / this->InputImagesnum;
				}
			}
		}
	}
	else if (this->InputImagetype == CV_16UC1) {
		if (this->InputImagesnum == 1) {
			this->ImageAverage = this->ImageAdd.clone();
		}
		else {
omp_set_num_threads(4);
#pragma omp parallel for
			for (int r = 0; r < this->Inputheight; r++) {
				for (int c = 0; c < this->Inputwidth; c++) {
					double sum = 1.0* this->ImageAdd.at<ushort>(r, c) + 1.0*(this->InputImagesnum - 1)*this->ImageAverage.at<ushort>(r, c);
					this->ImageAverage.at<ushort>(r, c) = sum / this->InputImagesnum;
				}
			}
		}
	}
	//
	return true;
}


bool ImagesAverageTool::Run_StandartDeviation() {
	if (this->InputImagesnum < 1 || this->Inputheight == 0 || this->Inputwidth == 0) {
		this->ImageAverage = cv::Mat(0, 0, CV_8UC1);
		this->ImageStandartDeviation = cv::Mat(0, 0, CV_8UC1);
		return false;
	}
	//
	if (this->InputImagetype == CV_8UC1) {
		if (this->InputImagesnum == 1) {
			this->ImageAverage = this->ImageAdd.clone();
			this->ImageStandartDeviation = cv::Mat(this->Inputheight, this->Inputwidth, this->InputImagetype, cv::Scalar(0));
		}
		else {
omp_set_num_threads(4);
#pragma omp parallel for
			for (int r = 0; r < this->Inputheight; r++) {
				uchar*  ImageAdddata = this->ImageAdd.ptr<uchar>(r);
				uchar*  ImageAveragedata = this->ImageAverage.ptr<uchar>(r);
				uchar*  ImageStandartDeviationdata = this->ImageStandartDeviation.ptr<uchar>(r);
				//
				for (int c = 0; c < this->Inputwidth; c++) {
					double sum = 1.0* ImageAdddata[c] + 1.0*(this->InputImagesnum - 1)*ImageAveragedata[c];
					double mean = sum / this->InputImagesnum;
					//
					ImageAveragedata[c] = mean;
					//
					sum = 1.0*pow(ImageAdddata[c] - mean, 2) + 1.0*(this->InputImagesnum - 1)*pow(ImageStandartDeviationdata[c],2);
					ImageStandartDeviationdata[c] = sqrt(sum / this->InputImagesnum);
				}
			}
		}
	}
	else if (this->InputImagetype == CV_16UC1) {
		if (this->InputImagesnum == 1) {
			this->ImageAverage = this->ImageAdd.clone();
			this->ImageStandartDeviation = cv::Mat(this->Inputheight, this->Inputwidth, this->InputImagetype, cv::Scalar(0));
		}
		else {
omp_set_num_threads(4);
#pragma omp parallel for
			for (int r = 0; r < this->Inputheight; r++) {
				ushort*  ImageAdddata = this->ImageAdd.ptr<ushort>(r);
				ushort*  ImageAveragedata = this->ImageAverage.ptr<ushort>(r);
				ushort*  ImageStandartDeviationdata = this->ImageStandartDeviation.ptr<ushort>(r);
				for (int c = 0; c < this->Inputwidth; c++) {
					double sum = 1.0* ImageAdddata[c] + 1.0*(this->InputImagesnum - 1)*ImageAveragedata[c];
					double mean = sum / this->InputImagesnum;
					//
					ImageAveragedata[c] = mean;
					//
					sum = 1.0*pow(ImageAdddata[c] - mean, 2) + 1.0*(this->InputImagesnum - 1)*pow(ImageStandartDeviationdata[c], 2);
					ImageStandartDeviationdata[c] = sqrt(sum / this->InputImagesnum);
				}
			}
		}
	}
	//
	return true;
}




bool ImagesAverageTool::Addimage(cv::Mat& InputImage, InsEllipse ellipse) {
	if (InputImage.channels()!=1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut_boundingbox(ellipse,InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0|| (abs(ROIwidth-this->Inputwidth)<0.1 && abs(ROIheight-this->Inputheight)<0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum ==1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}



bool ImagesAverageTool::Addimage(cv::Mat& InputImage, InsPolygon polygon) {
	if (InputImage.channels() != 1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut_boundingbox(polygon, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 || (abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}




bool ImagesAverageTool::Addimage(cv::Mat& InputImage, InsRectangle rectangle) {
	if (InputImage.channels() != 1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut(rectangle, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 || (abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}



bool ImagesAverageTool::Addimage(cv::Mat& InputImage, InsEllipticalAnnulusSection ellipsalarc) {
	if (InputImage.channels() != 1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut_boundingbox(ellipsalarc, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 ||( abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}


bool ImagesAverageTool::Addimage(cv::Mat& InputImage) {
	if (InputImage.channels() != 1) {
		return false;
	}
	//
	if ((this->InputImagesnum == 0 && InputImage.rows > 0 && InputImage.cols > 0) || (InputImage.cols == this->Inputwidth && InputImage.rows == this->Inputheight)) {
		this->ImageAdd = InputImage.clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = InputImage.rows;
		this->Inputwidth = InputImage.cols;
		this->InputImagetype = InputImage.type();
	}
	return true;
}



bool ImagesAverageTool::LoadResult(cv::Mat& ImageAverage_, cv::Mat& ImageStandartDeviation_, int InputImagesnum_) {
	if (ImageAverage_.rows != ImageStandartDeviation_.rows ||
		ImageAverage_.cols != ImageStandartDeviation_.cols || 
		ImageAverage_.rows == 0  || 
		ImageAverage_.cols == 0 ||
		InputImagesnum_== 0 ) {
		return false;
	}
	this->InputImagesnum = InputImagesnum_;
	this->Inputheight = ImageAverage_.rows;
	this->Inputwidth = ImageAverage_.cols;
	this->InputImagetype = ImageAverage_.type();
	//
	this->ImageStandartDeviation = ImageStandartDeviation_;   //.clone()
	this->ImageAverage = ImageAverage_;   //.clone()
	//
	return true;
}




bool ImagesAverageTool::LoadResult(cv::Mat& ImageAverage_, int InputImagesnum_) {
	if (ImageAverage_.rows == 0 ||
		ImageAverage_.cols == 0 ||
		InputImagesnum_ == 0) {
		return false;
	}
	this->InputImagesnum = InputImagesnum_;
	this->Inputheight = ImageAverage_.rows;
	this->Inputwidth = ImageAverage_.cols;
	this->InputImagetype = ImageAverage_.type();
	//
	this->ImageAverage = ImageAverage_;   //.clone()
	//
	return true;
}





/////////////////////////////////////////////////////////////////////////////////////////////////16range


bool ImagesAverageTool::Run_16range() {
	if (this->InputImagesnum < 1 || this->Inputheight == 0 || this->Inputwidth == 0) {
		this->ImageAverage = cv::Mat(0, 0, CV_16UC1);
		this->ImageMaskOut = cv::Mat(0, 0, CV_8UC1);
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->ImageAverage = this->ImageAdd.clone();
		this->ImageMaskOut = this->ImageMaskAdd.clone();
		//
		this->ImageValidCount = cv::Mat(this->ImageMaskOut.size(), CV_16UC1, cv::Scalar(0));
		//
omp_set_num_threads(4);
#pragma omp parallel for
		for (int r = 0; r < this->Inputheight;r++) {
			ushort*  ImageAveragedata = this->ImageAverage.ptr<ushort>(r);
			uchar* ImageMaskAdddata = this->ImageMaskAdd.ptr<uchar>(r);
			ushort*  ImageValidCountdata = this->ImageValidCount.ptr<ushort>(r);
			//
			for (int c = 0; c < this->Inputwidth; c++) {
				if (ImageMaskAdddata[c] != 0) {
					ImageValidCountdata[c] = 1;
				}
				else {
					ImageAveragedata[c] = 0;
				}
			}
		}
	}
	else {
omp_set_num_threads(4);
#pragma omp parallel for
		for (int r = 0; r < this->Inputheight; r++) {
			ushort*  ImageAdddata = this->ImageAdd.ptr<ushort>(r);
			ushort*  ImageAveragedata = this->ImageAverage.ptr<ushort>(r);

			uchar* ImageMaskAdddata = this->ImageMaskAdd.ptr<uchar>(r);
			ushort*  ImageValidCountdata = this->ImageValidCount.ptr<ushort>(r);
			uchar* ImageMaskOutdata = this->ImageMaskOut.ptr<uchar>(r);
			//
			for (int c = 0; c < this->Inputwidth; c++) {
				if (ImageMaskAdddata[c] != 0) {
					ImageValidCountdata[c]++;
					//
					int validcount = ImageValidCountdata[c];
					//
					double sum = 1.0* ImageAdddata[c] + 1.0*(validcount - 1)*ImageAveragedata[c];
					ImageAveragedata[c] = sum / validcount;
					ImageMaskOutdata[c] = 255;
				}
			}
		}
	}
	//
	return true;
}




bool ImagesAverageTool::Run_StandartDeviation_16range() {
	if (this->InputImagesnum < 1 ||
		this->Inputheight == 0 ||
		this->Inputwidth == 0) {
		this->ImageAverage = cv::Mat(0, 0, CV_16UC1);
		this->ImageStandartDeviation = cv::Mat(0, 0, CV_16UC1);
		this->ImageMaskOut = cv::Mat(0, 0, CV_8UC1);
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->ImageAverage = this->ImageAdd.clone();
		this->ImageStandartDeviation = cv::Mat(this->Inputheight, this->Inputwidth, this->InputImagetype, cv::Scalar(0));
		this->ImageMaskOut = this->ImageMaskAdd.clone();
		//
		//
		this->ImageValidCount = cv::Mat(this->ImageMaskOut.size(), CV_16UC1, cv::Scalar(0));
omp_set_num_threads(4);
#pragma omp parallel for
		for (int r = 0; r < this->Inputheight; r++) {
			ushort*  ImageAveragedata = this->ImageAverage.ptr<ushort>(r);
			ushort*  ImageStandartDeviationdata = this->ImageStandartDeviation.ptr<ushort>(r);
			uchar* ImageMaskAdddata = this->ImageMaskAdd.ptr<uchar>(r);
			ushort*  ImageValidCountdata = this->ImageValidCount.ptr<ushort>(r);
			//
			for (int c = 0; c < this->Inputwidth; c++) {
				if (ImageMaskAdddata[c] != 0) {
					ImageValidCountdata[c] = 1;
				}
				else {
					ImageAveragedata [c]= 0;
					ImageStandartDeviationdata[c] = 0;
				}
			}
		}
	}
	else {
omp_set_num_threads(4);
#pragma omp parallel for
		for (int r = 0; r < this->Inputheight; r++) {
			ushort*  ImageAdddata = this->ImageAdd.ptr<ushort>(r);
			ushort*  ImageAveragedata = this->ImageAverage.ptr<ushort>(r);
			ushort*  ImageStandartDeviationdata = this->ImageStandartDeviation.ptr<ushort>(r);

			uchar* ImageMaskAdddata = this->ImageMaskAdd.ptr<uchar>(r);
			ushort*  ImageValidCountdata = this->ImageValidCount.ptr<ushort>(r);
			uchar* ImageMaskOutdata = this->ImageMaskOut.ptr<uchar>(r);
			//
			for (int c = 0; c < this->Inputwidth; c++) {
				if (ImageMaskAdddata[c] != 0) {
					ImageValidCountdata[c]++;
					//
					int validcount = ImageValidCountdata[c];
					//
					double sum = 1.0* ImageAdddata[c] + 1.0*(validcount - 1)*ImageAveragedata[c];
					double mean = sum / validcount;
					ImageAveragedata[c] = mean;
					//
					sum = 1.0*pow(ImageAdddata[c] - mean, 2) + 1.0*(validcount - 1)*pow(ImageStandartDeviationdata[c], 2);
					ImageStandartDeviationdata[c] = sqrt(sum / validcount);
					//
					ImageMaskOutdata[c] = 255;
				}
			}
		}
	}
	
	//
	return true;
}





bool ImagesAverageTool::Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsEllipse ellipse) {
	if (InputImage.cols != InputMaskImage.cols ||
		InputImage.rows != InputMaskImage.rows ||
		InputImage.type() != CV_16UC1 ||
		InputMaskImage.type() != CV_8UC1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut_boundingbox(ellipse, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 || (abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->ImageMaskAdd = InputMaskImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}



bool ImagesAverageTool::Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsPolygon polygon) {
	if (InputImage.cols != InputMaskImage.cols ||
		InputImage.rows != InputMaskImage.rows ||
		InputImage.type() != CV_16UC1 ||
		InputMaskImage.type() != CV_8UC1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut_boundingbox(polygon, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 || (abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->ImageMaskAdd = InputMaskImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}



bool ImagesAverageTool::Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsRectangle rectangle) {
	if (InputImage.cols != InputMaskImage.cols ||
		InputImage.rows != InputMaskImage.rows ||
		InputImage.type() != CV_16UC1 ||
		InputMaskImage.type() != CV_8UC1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut(rectangle, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 || (abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->ImageMaskAdd = InputMaskImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}



bool ImagesAverageTool::Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsEllipticalAnnulusSection ellipsalarc) {
	if (InputImage.cols != InputMaskImage.cols ||
		InputImage.rows != InputMaskImage.rows ||
		InputImage.type() != CV_16UC1 ||
		InputMaskImage.type() != CV_8UC1) {
		return false;
	}
	//
	double ROIx, ROIy, ROIwidth, ROIheight;
	bool flag = this->CreateMaskCut_boundingbox(ellipsalarc, InputImage.cols, InputImage.rows, 1, 255, ROIx, ROIy, ROIwidth, ROIheight);
	if (!flag) {
		return false;
	}
	//
	if (this->InputImagesnum == 0 || (abs(ROIwidth - this->Inputwidth) < 0.1 && abs(ROIheight - this->Inputheight) < 0.1)) {
		this->ImageAdd = InputImage(this->maskrect.Trans()).clone();
		this->ImageMaskAdd = InputMaskImage(this->maskrect.Trans()).clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = this->maskrect.height;
		this->Inputwidth = this->maskrect.width;
		this->InputImagetype = InputImage.type();
	}
	return true;
}


bool ImagesAverageTool::Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage) {
	if (InputImage.cols != InputMaskImage.cols ||
		InputImage.rows != InputMaskImage.rows ||
		InputImage.type() != CV_16UC1 ||
		InputMaskImage.type() != CV_8UC1) {
		return false;
	}
	//
	if ((this->InputImagesnum == 0 && InputImage.rows > 0 && InputImage.cols > 0) || (InputImage.cols == this->Inputwidth && InputImage.rows == this->Inputheight)) {
		this->ImageAdd = InputImage.clone();
		this->ImageMaskAdd = InputMaskImage.clone();
		this->InputImagesnum++;
	}
	else {
		return false;
	}
	//
	if (this->InputImagesnum == 1) {
		this->Inputheight = InputImage.rows;
		this->Inputwidth = InputImage.cols;
		this->InputImagetype = InputImage.type();
	}
	return true;
}





bool ImagesAverageTool::LoadResult_16range(cv::Mat& ImageAverage_, cv::Mat& ImageStandartDeviation_, cv::Mat& ImageMask_, cv::Mat& ImageValidCount_, int InputImagesnum_) {
	if (ImageAverage_.rows != ImageStandartDeviation_.rows ||
		ImageAverage_.cols != ImageStandartDeviation_.cols ||
		ImageAverage_.rows == 0 ||
		ImageAverage_.cols == 0 ||
		InputImagesnum_ == 0) {
		return false;
	}
	this->InputImagesnum = InputImagesnum_;
	this->Inputheight = ImageAverage_.rows;
	this->Inputwidth = ImageAverage_.cols;
	this->InputImagetype = ImageAverage_.type();
	//
	this->ImageStandartDeviation = ImageStandartDeviation_;   //.clone()
	this->ImageAverage = ImageAverage_;   //.clone()
	this->ImageValidCount = ImageValidCount_;//.clone()
	this->ImageMaskOut = ImageMask_;

	//
	return true;
}




bool ImagesAverageTool::LoadResult_16range(cv::Mat& ImageAverage_, cv::Mat& ImageMask_, cv::Mat& ImageValidCount_, int InputImagesnum_) {
	if (ImageAverage_.rows == 0 ||
		ImageAverage_.cols == 0 ||
		InputImagesnum_ == 0) {
		return false;
	}
	this->InputImagesnum = InputImagesnum_;
	this->Inputheight = ImageAverage_.rows;
	this->Inputwidth = ImageAverage_.cols;
	this->InputImagetype = ImageAverage_.type();
	//
	this->ImageAverage = ImageAverage_;   //.clone()
	this->ImageValidCount = ImageValidCount_;   //.clone()
	this->ImageMaskOut = ImageMask_;
	//
	return true;
}


