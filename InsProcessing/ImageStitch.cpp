#include"pch.h"
//#include"ImageStitch.h"
//
//
//
//ImageStitchTool::ImageStitchTool() {
//	this->InputImages.clear();
//	this->Calibinfos_posi.clear();
//	this->Calibinfos_nega.clear();
//	this->m_iimagesnum = 0;
//	this->m_iimagesnum_x = 0;
//	this->m_iimagesnum_y = 0;
//	//
//	this->height = 0;
//	this->width = 0;
//}
//
//
//
//
//void ImageStitchTool::setparameters(ImageStitchParams params) {
//	this->InputImages.clear();
//	this->Calibinfos_posi.clear();
//	this->Calibinfos_nega.clear();
//	//
//	this->m_iimagesnum = params.imagesnum;
//	//硬拼接
//	this->m_iFlagDirection = params.FlagDirection;                //0:x,1:y
//	this->m_iFlagAutoClearOrFill = params.FlagAutoClearOrFill;    //0:clear,1:fill
//	//模板拼接
//	this->m_iimagesnum_x = params.imagesnum_x;
//	this->m_iimagesnum_y = params.imagesnum_y;
//	this->m_iFlagOverlap = params.FlagOverlap;                    //0:均值1:最大值2:最小值3:接尾
//}
//
//
//
//
////
//bool ImageStitchTool::Addimage(cv::Mat& InputImage) {
//	if (InputImage.rows == 0 || InputImage.cols == 0 || InputImage.type() != CV_8UC1) {
//		return false;
//	}
//	//
//	if (this->InputImages.size() == 0) {
//		this->height = InputImage.rows;
//		this->width = InputImage.cols;
//		this->InputImages.push_back(InputImage);
//	}
//	else {
//		if (InputImage.rows == this->height && InputImage.cols == this->width) {
//			this->InputImages.push_back(InputImage);
//		}
//		else {
//			return false;
//		}
//	}
//	//
//	return true;
//}
//
//
//
//bool ImageStitchTool::Replaceimage(cv::Mat& InputImage, int index) {
//	if (InputImage.rows == 0 || InputImage.cols == 0 || InputImage.type() != CV_8UC1) {
//		return false;
//	}
//	//
//	if (index < this->InputImages.size() && index >= 0) {
//		if (InputImage.rows == this->height && InputImage.cols == this->width) {
//			this->InputImages[index] = InputImage;
//		}
//		else {
//			return false;
//		}
//	}
//	else {
//		return false;
//	}
//	//
//	return true;
//}
//
//
//bool ImageStitchTool::Clearimages() {
//	this->InputImages.clear();
//	return true;
//}
//
//
//
//
//
////硬拼接
//bool  ImageStitchTool::RunImageStitch0(cv::Mat & ImageResult) {
//	if ((m_iFlagAutoClearOrFill == 0 && this->InputImages.size() < this->m_iimagesnum) || this->InputImages.size() == 0) {
//		return false;
//	}
//	//
//	int imagesize = 0;
//	if (m_iFlagAutoClearOrFill == 0) {
//		imagesize = this->m_iimagesnum;
//	}
//	else {
//		imagesize = min(this->m_iimagesnum, (int)this->InputImages.size());
//	}
//	//
//	if (m_iFlagDirection == 0) {
//		//横向拼接
//		ImageResult = cv::Mat(this->height, this->width*this->m_iimagesnum, CV_8UC1, cv::Scalar(0));
//		//
//		for (int i = 0; i < imagesize; i++) {
//			this->InputImages[i].copyTo(ImageResult(cv::Rect(i*this->width, 0, this->width, this->height)));
//		}
//	}
//	else {
//		//纵向拼接
//		ImageResult = cv::Mat(this->height*this->m_iimagesnum, this->width, CV_8UC1, cv::Scalar(0));
//		//
//		for (int i = 0; i < imagesize; i++) {
//			this->InputImages[i].copyTo(ImageResult(cv::Rect(0, i*this->height, this->width, this->height)));
//		}
//	}
//	//
//	if (m_iFlagAutoClearOrFill == 0) {
//		this->InputImages.clear();
//	}
//	return true;
//}
//
//
//
//
//
//
//
//
//
//
//
////标定拼接
//bool  ImageStitchTool::RunImageStitch1_Calib() {
//	//
//	this->Calibinfos_posi.clear();
//	this->Calibinfos_nega.clear();
//	//
//	if (this->InputImages.size() < this->m_iimagesnum) {
//		return false;
//	}
//	//
//	vector<cv::Mat>  Rotates;
//	vector<cv::Mat>  Translates;
//	//
//	for (int i = 0; i < this->m_iimagesnum; i++) {
//		//
//		CornerPoints* Points;
//		double e1, e2, e3, e4, e5, e6, rms;
//		int num = 0;
//		Points = InsCalibCheckerBoardTrain(this->InputImages[i].data, this->InputImages[i].step, this->InputImages[i].cols, this->InputImages[i].rows, 2, 2, 0.05, CalibationMode::Linear, CalibCalibrationFiducialationMode::DataMatrix, e1, e2, e3, e4, e5, e6, rms, num);
//		DisposeCornce(Points);
//		if (num < 3) {
//			return false;
//		}
//		//
//		Rotates.push_back((cv::Mat_<double>(2, 2) << e1, e2, e3, e4));
//		Translates.push_back((cv::Mat_<double>(2, 1) << e5, e6));
//	}
//	//
//	for (int i = 0; i < this->m_iimagesnum; i++) {
//		if (i == 0) {
//			//Eigen::Matrix<double, 2, 2> rposi;
//			//rposi << Rotates[0].at<double>(0, 0), Rotates[0].at<double>(0, 1),
//			//		Rotates[0].at<double>(1, 0), Rotates[0].at<double>(1, 1);
//			//Eigen::Matrix<double, 2, 1> tposi(Translates[0].at<double>(0, 0), Translates[0].at<double>(1, 0));
//			Eigen::Matrix<double, 2, 2> rposi;
//			rposi << 1, 0, 0, 1;
//			Eigen::Matrix<double, 2, 1> tposi(0, 0);
//			////
//			this->Calibinfos_posi.push_back(std::make_pair(rposi, tposi));
//			this->Calibinfos_nega.push_back(std::make_pair(rposi.transpose(), -rposi.transpose()*tposi));
//		}
//		else {
//			cv::Mat Rotatediinvert = Rotates[i].inv();
//			cv::Mat R_rel = Rotates[0] * Rotatediinvert;
//			cv::Mat T_rel = Rotates[0] * (-Rotatediinvert * Translates[i]) + Translates[0];
//			////
//			Eigen::Matrix<double, 2, 2> rposi;
//			rposi << R_rel.at<double>(0, 0), R_rel.at<double>(0, 1),
//				R_rel.at<double>(1, 0), R_rel.at<double>(1, 1);
//			Eigen::Matrix<double, 2, 1> tposi(T_rel.at<double>(0, 0), T_rel.at<double>(1, 0));
//			//
//			this->Calibinfos_posi.push_back(std::make_pair(rposi, tposi));
//			this->Calibinfos_nega.push_back(std::make_pair(rposi.transpose(), -rposi.transpose()*tposi));
//		}
//	}
//	//
//	return true;
//}
//
//
//// 计算双线性插值
//double bilinearInterpolate(const cv::Mat& image, double x, double y) {
//	int x0 = std::floor(x);
//	int y0 = std::floor(y);
//	int x1 = x0 + 1;
//	int y1 = y0 + 1;
//
//	double x_frac = x - x0;
//	double y_frac = y - y0;
//
//	// 确保坐标在图像范围内
//	x0 = std::max(0, std::min(x0, image.cols - 1));
//	x1 = std::max(0, std::min(x1, image.cols - 1));
//	y0 = std::max(0, std::min(y0, image.rows - 1));
//	y1 = std::max(0, std::min(y1, image.rows - 1));
//
//	double q11 = image.at<uchar>(y0, x0);
//	double q21 = image.at<uchar>(y0, x1);
//	double q12 = image.at<uchar>(y1, x0);
//	double q22 = image.at<uchar>(y1, x1);
//
//	double r1 = (1 - x_frac) * q11 + x_frac * q21;
//	double r2 = (1 - x_frac) * q12 + x_frac * q22;
//
//	return (1 - y_frac) * r1 + y_frac * r2;
//}
//
//
//
//void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy, Eigen::Matrix<double, 2, 2> matrixtransform, double translationX, double translationY) {
//	Eigen::Matrix<double, 2, 1> input = { inputPointx,inputPointy };
//	Eigen::Matrix<double, 2, 1> transXY = { translationX,translationY };
//	Eigen::Matrix<double, 2, 1> inputmapped = matrixtransform * input + transXY;
//	outputPointx = inputmapped(0, 0);
//	outputPointy = inputmapped(1, 0);
//
//}
//
//
//
//
//bool  ImageStitchTool::RunImageStitch1_Stitch(cv::Mat & ImageResult) {
//	if (this->InputImages.size() != this->Calibinfos_posi.size() || this->Calibinfos_posi.size() < 1 || this->InputImages.size() != this->m_iimagesnum) {
//		return false;
//	}
//	//
//	ImageResult = cv::Mat(this->height*this->m_iimagesnum_y, this->width*this->m_iimagesnum_x, CV_8UC1, cv::Scalar(0));
//	//
//	for (int i = 0; i < this->m_iimagesnum; i++) {
//		if (i == 0) {
//			this->InputImages[0].copyTo(ImageResult(cv::Rect(0, 0, this->width, this->height)));
//		}
//		else {
//			//计算目标图的边界
//			vector<double> cornersx = { 0,1.0*this->width ,1.0*this->width,0 };
//			vector<double> cornersy = { 0,0,1.0*this->height,1.0*this->height };
//			//
//			InsPolygon polygon;
//			for (int j = 0; j < cornersx.size(); j++) {
//				double cx, cy;
//				MapPoint(cornersx[j], cornersy[j], cx, cy, this->Calibinfos_posi[i].first, this->Calibinfos_posi[i].second(0, 0), this->Calibinfos_posi[i].second(1, 0));
//				//
//				polygon.points.push_back(cv::Point2f(cx, cy));
//			}
//			//
//			double temp;
//			this->CreateMaskCut(polygon, ImageResult.cols, ImageResult.rows, 0, 255, temp, temp, temp, temp);
//			//
//			int r_start = this->maskrect.y;
//			int r_end = this->maskrect.y + this->maskrect.height;
//			int c_start = this->maskrect.x;
//			int c_end = this->maskrect.x + this->maskrect.width;
//			//
//			for (int r = r_start; r < r_end; r++) {
//				for (int c = c_start; c < c_end; c++) {
//					double c1, r1;
//					MapPoint(c, r, c1, r1, this->Calibinfos_nega[i].first, this->Calibinfos_nega[i].second(0, 0), this->Calibinfos_nega[i].second(1, 0));
//					//
//					ImageResult.at<uchar>(r, c) = bilinearInterpolate(this->InputImages[i], c1, r1);
//				}
//			}
//
//		}
//	}
//	//
//	return true;
//}