
#include"pch.h"
#include"CircularUnwrapping.h"

circularUnwrappingTool::circularUnwrappingTool() {
	this->m_dscalining_x = 1.0;
	this->m_dscalining_y = 1.0;
	this->m_iInterpolation_type = 0;
}

void circularUnwrappingTool::setparameters(circularUnwrappingParams params) {
	this->m_dscalining_x = params.scalining_x;
	this->m_dscalining_y = params.scalining_y;
	this->m_iInterpolation_type = params.Interpolation_type;
}












bool circularUnwrappingTool::Run_8grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection ellipsearc) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0 || ImageInput.type()!=CV_8UC1) {
		return false;
	}
	if (abs(ellipsearc.radiusl - ellipsearc.radiuss) > 1e-3) {   //abs(ellipsearc.radiusl - ellipsearc.radiuss) > 1e-3
		return ellipsearcUnwrappingToolRun_8grey(ImageInput, ImageResult, ellipsearc);
	}
	else {
		return circularUnwrappingToolRun_8grey( ImageInput, ImageResult,  ellipsearc);
	}
}


bool circularUnwrappingTool::Run_16grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection ellipsearc) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0 || ImageInput.type() != CV_16UC1) {
		return false;
	}
	if (1) {  //abs(ellipsearc.radiusl - ellipsearc.radiuss) > 1e-3
		return ellipsearcUnwrappingToolRun_16grey(ImageInput, ImageResult, ellipsearc);
	}
	else {
		return circularUnwrappingToolRun_16grey(ImageInput, ImageResult, ellipsearc);
	}
}



bool circularUnwrappingTool::Run_16range(cv::Mat& ImageInput, cv::Mat& ImageInputMask, cv::Mat& ImageResult, cv::Mat& ImageResultMask, InsEllipticalAnnulusSection ellipsearc) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0 || ImageInput.type() != CV_16UC1) {
		return false;
	}
	if (1) {//abs(ellipsearc.radiusl - ellipsearc.radiuss) > 1e-3
		return ellipsearcUnwrappingToolRun_16range(ImageInput, ImageInputMask,ImageResult, ImageResultMask, ellipsearc);
	}
	else {
		return circularUnwrappingToolRun_16range(ImageInput, ImageInputMask, ImageResult, ImageResultMask, ellipsearc);
	}
}











#include <omp.h>




bool circularUnwrappingTool::circularUnwrappingToolRun_8grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	if (abs(circular.radiusl - circular.radiuss) > 1e-10) {
		return false;
	}
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	double x = circular.x;
	double y = circular.y;
	double radiusinside, radiusoutside;
	if (circular.radiusspan > 1) {
		radiusoutside = circular.radiusl*circular.radiusspan;
		radiusinside = circular.radiusl;
	}
	else {
		radiusoutside = circular.radiusl;
		radiusinside = circular.radiusl*circular.radiusspan;
	}
	double anglestart = -circular.angleStart;
	double angleSpan = -circular.angleSpan;
	if (angleSpan < 0) {
		anglestart = anglestart + angleSpan;
		angleSpan *= -1;
	}
	//
	int heightresult = round(radiusoutside - radiusinside);
	int widthresult = round((abs(angleSpan)*radiusoutside + abs(angleSpan) * radiusinside)*0.5);
	if (heightresult < 1 || widthresult < 1) {
		return false;
	}
	ImageResult = cv::Mat(heightresult, widthresult, ImageInput.type(), cv::Scalar(0));
	//
	//Mat imagpedisplay = ImageInput.clone();
	//
	bool returnFlag = true;
omp_set_num_threads(4);
#pragma omp parallel for shared(returnFlag)
	for (int c = 0; c < widthresult; c++) {
		double angle__ = anglestart + 1.0 / (0.5*(radiusoutside + radiusinside))*c;
		double sinangle = sin(angle__);
		double cosangle = cos(angle__);
		float middlex_col = x + cosangle * 0.5*(radiusoutside + radiusinside);
		float middley_col = y - sinangle * 0.5*(radiusoutside + radiusinside);
		for (int r = 0; r < heightresult; r++) {
			float rho = heightresult * 0.5 - r;
			//
			int srcCol = middlex_col + cosangle * rho;
			int	srcRow = middley_col - sinangle * rho;
			if (srcCol<0 || srcCol>width - 1 ||
				srcRow<0 || srcRow>height - 1) {
                   #pragma omp critical  // 使用 critical 来安全地修改共享变量
					{
						returnFlag = false;
					}
					continue;
			}
			//
			if (this->m_iInterpolation_type==0) {
				//////[1]【双线性插值】
				ImageResult.at<uchar>(r, widthresult - 1 - c) = BilinearInterpolation_uchar(ImageInput, srcCol, srcRow);
			}
			else {
				////[2]【最近邻插值】
				ImageResult.at<uchar>(r, widthresult - 1 - c) = ImageInput.at<uchar>(srcRow, srcCol);
			}
			//
			//imagpedisplay.at<uchar>(srcRow, srcCol) = 255;
		}
	}
	if (returnFlag==false) {
		ImageResult = cv::Mat(0, 0, ImageInput.type(), cv::Scalar(0));
		return false;
	}
	//
	////
	if (abs(this->m_dscalining_x - 1.0) < 1e-3 && abs(this->m_dscalining_y - 1.0) < 1e-3) {

	}
	else {

		cv::resize(ImageResult, ImageResult, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
	}
	//
	return true;
}





bool circularUnwrappingTool::circularUnwrappingToolRun_16grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	if (abs(circular.radiusl - circular.radiuss) > 1e-10) {
		return false;
	}
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	double x = circular.x;
	double y = circular.y;
	double radiusinside, radiusoutside;
	if (circular.radiusspan > 1) {
		radiusoutside = circular.radiusl*circular.radiusspan;
		radiusinside = circular.radiusl;
	}
	else {
		radiusoutside = circular.radiusl;
		radiusinside = circular.radiusl*circular.radiusspan;
	}
	double anglestart = -circular.angleStart;
	double angleSpan = -circular.angleSpan;
	if (angleSpan < 0) {
		anglestart = anglestart + angleSpan;
		angleSpan *= -1;
	}
	//
	int heightresult = round(radiusoutside - radiusinside);
	int widthresult = round((abs(angleSpan)*radiusoutside + abs(angleSpan) * radiusinside)*0.5);
	if (heightresult < 1 || widthresult < 1) {
		return false;
	}
	ImageResult = cv::Mat(heightresult, widthresult, ImageInput.type(), cv::Scalar(0));
	//
	//Mat imagpedisplay = ImageInput.clone();
	//
	bool returnFlag = true;
omp_set_num_threads(4);
#pragma omp parallel for shared(returnFlag)
	for (int c = 0; c < widthresult; c++) {
		double angle__ = anglestart + 1.0 / (0.5*(radiusoutside + radiusinside))*c;
		double sinangle = sin(angle__);
		double cosangle = cos(angle__);
		float middlex_col = x + cosangle * 0.5*(radiusoutside + radiusinside);
		float middley_col = y - sinangle * 0.5*(radiusoutside + radiusinside);
		for (int r = 0; r < heightresult; r++) {
			float rho = heightresult * 0.5 - r;
			//
			int srcCol = middlex_col + cosangle * rho;
			int	srcRow = middley_col - sinangle * rho;
			if (srcCol<0 || srcCol>width - 1 ||
				srcRow<0 || srcRow>height - 1) {
                   #pragma omp critical  // 使用 critical 来安全地修改共享变量
					{
						returnFlag = false;
					}
					continue;
			}
			//
			if (this->m_iInterpolation_type == 0) {
				////[1]【双线性插值】
				ImageResult.at<ushort>(r, widthresult - 1 - c) = BilinearInterpolation_ushort(ImageInput, srcCol, srcRow);
			}
			else {
				////[2]【最近邻插值】
				ImageResult.at<ushort>(r, widthresult - 1 - c) = ImageInput.at<ushort>(srcRow, srcCol);
			}
			//
			//imagpedisplay.at<uchar>(srcRow, srcCol) = 255;
		}
	}
	if (returnFlag == false) {
		ImageResult = cv::Mat(0, 0, ImageInput.type(), cv::Scalar(0));
		return false;
	}
	//
	////
	if (abs(this->m_dscalining_x - 1.0) < 1e-3 && abs(this->m_dscalining_y - 1.0) < 1e-3) {

	}
	else {

		cv::resize(ImageResult, ImageResult, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
	}
	//
	return true;
}





bool circularUnwrappingTool::circularUnwrappingToolRun_16range(cv::Mat& ImageInput, cv::Mat& ImageInputMask, cv::Mat& ImageResult, cv::Mat& ImageResultMask, InsEllipticalAnnulusSection circular) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	if (abs(circular.radiusl - circular.radiuss) > 1e-10) {
		return false;
	}
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	double x = circular.x;
	double y = circular.y;
	double radiusinside, radiusoutside;
	if (circular.radiusspan > 1) {
		radiusoutside = circular.radiusl*circular.radiusspan;
		radiusinside = circular.radiusl;
	}
	else {
		radiusoutside = circular.radiusl;
		radiusinside = circular.radiusl*circular.radiusspan;
	}
	double anglestart = -circular.angleStart;
	double angleSpan = -circular.angleSpan;
	if (angleSpan < 0) {
		anglestart = anglestart + angleSpan;
		angleSpan *= -1;
	}
	//
	int heightresult = round(radiusoutside - radiusinside);
	int widthresult = round((abs(angleSpan)*radiusoutside + abs(angleSpan) * radiusinside)*0.5);
	if (heightresult < 1 || widthresult < 1) {
		return false;
	}
	ImageResult = cv::Mat(heightresult, widthresult, ImageInput.type(), cv::Scalar(0));
	ImageResultMask = cv::Mat(heightresult, widthresult, CV_8UC1, cv::Scalar(0));

	//
	//Mat imagpedisplay = ImageInput.clone();
	//
	bool returnFlag = true;
omp_set_num_threads(4);
#pragma omp parallel for shared(returnFlag)
	for (int c = 0; c < widthresult; c++) {
		double angle__ = anglestart + 1.0 / (0.5*(radiusoutside + radiusinside))*c;
		double sinangle = sin(angle__);
		double cosangle = cos(angle__);
		float middlex_col = x + cosangle * 0.5*(radiusoutside + radiusinside);
		float middley_col = y - sinangle * 0.5*(radiusoutside + radiusinside);
		for (int r = 0; r < heightresult; r++) {
			float rho = heightresult * 0.5 - r;
			//
			int srcCol = middlex_col + cosangle * rho;
			int	srcRow = middley_col - sinangle * rho;
			if (srcCol<0 || srcCol>width - 1 ||
				srcRow<0 || srcRow>height - 1) {
                    #pragma omp critical  // 使用 critical 来安全地修改共享变量
					{
						returnFlag = false;
					}
					continue;
			}
			if (ImageInputMask.at<uchar>(srcRow, srcCol) == 0) {
				ImageResult.at<ushort>(r, widthresult - 1 - c) = 0;
				ImageResultMask.at<uchar>(r, widthresult - 1 - c) = 0;
			}
			else {
				if (this->m_iInterpolation_type == 0) {
					////[1]【双线性插值】
					ImageResult.at<ushort>(r, widthresult - 1 - c) = BilinearInterpolation_ushort(ImageInput, srcCol, srcRow);
					ImageResultMask.at<uchar>(r, widthresult - 1 - c) = 255;
				}
				else {
					////[2]【最近邻插值】
					ImageResult.at<ushort>(r, widthresult - 1 - c) = ImageInput.at<ushort>(srcRow, srcCol);
					ImageResultMask.at<uchar>(r, widthresult - 1 - c) = 255;
				}
				//
				//imagpedisplay.at<uchar>(srcRow, srcCol) = 255;
			}
		}
	}
	if (returnFlag == false) {
		ImageResult = cv::Mat(0, 0, ImageInput.type(), cv::Scalar(0));
		ImageResultMask = cv::Mat(0, 0, CV_8UC1, cv::Scalar(0));
		//
		return false;
	}
	////
	if (abs(this->m_dscalining_x - 1.0) < 1e-3 && abs(this->m_dscalining_y - 1.0) < 1e-3) {

	}
	else {

		cv::resize(ImageResult, ImageResult, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
		cv::resize(ImageResultMask, ImageResultMask, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
	}
	//
	return true;
}






bool circularUnwrappingTool::ellipsearcUnwrappingToolRun_8grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection ellipsearc) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//if (abs(circular.radiusl - circular.radiuss) > 1e-10) {
	//	return false;
	//}
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	double x = ellipsearc.x;
	double y = ellipsearc.y;
	double radiusinsidel, radiusoutsidel;
	double radiusinsides, radiusoutsides;
	if (ellipsearc.radiusspan > 1) {
		radiusoutsidel = ellipsearc.radiusl*ellipsearc.radiusspan;
		radiusinsidel = ellipsearc.radiusl;
		//
		radiusoutsides = ellipsearc.radiuss*ellipsearc.radiusspan;
		radiusinsides = ellipsearc.radiuss;
	}
	else {
		radiusoutsidel = ellipsearc.radiusl;
		radiusinsidel = ellipsearc.radiusl*ellipsearc.radiusspan;
		//
		radiusoutsides = ellipsearc.radiuss;
		radiusinsides = ellipsearc.radiuss*ellipsearc.radiusspan;
	}
	double anglestart = -ellipsearc.angleStart;
	double angleSpan = -ellipsearc.angleSpan;
	if (angleSpan < 0) {
		anglestart = anglestart + angleSpan;
		angleSpan *= -1;
	}
	double angle = ellipsearc.angle;



	//
	//Mat display;
	//cvtColor(ImageInput, display, cv::COLOR_GRAY2BGR);
	//cv::ellipse(display, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusoutsidel * 2, radiusoutsides * 2), RAD2DEG(angle)), Scalar(0, 0, 255));
	//cv::ellipse(display, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusinsidel * 2, radiusinsides * 2), RAD2DEG(angle)), Scalar(0, 255, 0));
	//cv::ellipse(display, cv::RotatedRect(cv::Point2d(x, y), cv::Size2d(radiusinsidel + radiusoutsidel, radiusinsides + radiusoutsides), RAD2DEG(angle)), Scalar(0, 255, 255));

	//DrawLineIns_color(display, InsLine(x, y, angle - anglestart), Scalar(128, 0, 0));
	//DrawLineIns_color(display, InsLine(x, y, angle - anglestart - 0.5*angleSpan), Scalar(30, 0, 0));
	//DrawLineIns_color(display, InsLine(x, y, angle - anglestart - angleSpan), Scalar(255, 0, 0));




	//获取当前椭圆环最大的半长轴和最小的半长轴
	double maxhalfradius, minhalfradius;
	if (angleSpan > PI - 1e-10) {
		maxhalfradius = radiusoutsides - radiusinsides;
		minhalfradius = radiusoutsidel - radiusinsidel;
	}
	else {
		vector<double> halfradiuses;
		//anglestart时的半长轴
		halfradiuses.push_back(getRadiusAtAngle(angle, radiusoutsides, radiusoutsidel, angle - anglestart) - getRadiusAtAngle(angle, radiusinsides, radiusinsidel, angle - anglestart));
		//angleend时的半长轴
		halfradiuses.push_back(getRadiusAtAngle(angle, radiusoutsides, radiusoutsidel, angle - anglestart - angleSpan) - getRadiusAtAngle(angle, radiusinsides, radiusinsidel, angle - anglestart - angleSpan));
		//angle途经的半长轴
		double twoPI_anglestart = normalizeAngle_2PI(angle - anglestart - angleSpan);
		double twoPI_anglel_0 = normalizeAngle_2PI(angle);
		double twoPI_anglel_1 = normalizeAngle_2PI(angle + PI);
		double twoPI_angles_0 = normalizeAngle_2PI(angle + halfPI);
		double twoPI_angles_1 = normalizeAngle_2PI(angle + halfPI + PI);
# define ACCURACY 1e-4
		if ((twoPI_anglel_0 > twoPI_anglestart - Accurateness && twoPI_anglel_0 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_anglel_0 > -ACCURACY && twoPI_anglel_0 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsidel - radiusinsidel);
		}
		if ((twoPI_anglel_1 > twoPI_anglestart - ACCURACY && twoPI_anglel_1 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_anglel_1 > -ACCURACY && twoPI_anglel_1 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsidel - radiusinsidel);
		}
		if ((twoPI_angles_0 > twoPI_anglestart - ACCURACY && twoPI_angles_0 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_angles_0 > -ACCURACY && twoPI_angles_0 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsides - radiusinsides);

		}
		if ((twoPI_angles_1 > twoPI_anglestart - ACCURACY && twoPI_angles_1 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_angles_1 > -ACCURACY && twoPI_angles_1 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsides - radiusinsides);
		}
		//
		maxhalfradius = *max_element(halfradiuses.begin(), halfradiuses.end());
		minhalfradius = *min_element(halfradiuses.begin(), halfradiuses.end());
	}


	//
	int heightresult = round(0.5*(maxhalfradius + minhalfradius));
	//
	double deltaTheta = atan2(0.15, max(0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides)));
	int numSegments = angleSpan / deltaTheta;
	//
	//vector<cv::Point> pointsonellipseArc = ellipseArcLength_pixels(0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides), angle - anglestart - angleSpan, angleSpan, angle, numSegments);
	//int widthresult = pointsonellipseArc.size();
	//int widthresult1 = round(ellipseArcLength( 0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides), angle - anglestart - angleSpan, angleSpan, angle, numSegments));

	vector<cv::Point2f> pointsonellipseArc;
	int widthresult = round(ellipseArcLength(pointsonellipseArc, 0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides), angle - anglestart - angleSpan, angleSpan, angle, numSegments));

	//double deltaTheta1 = atan2(0.1, max(radiusoutsidel, radiusoutsides));
	//int numSegments1 = angleSpan / deltaTheta1;
	//int widthresultout = round(ellipseArcLength(radiusoutsidel,radiusoutsides , angle - anglestart - angleSpan, angleSpan, angle, numSegments));
	//double deltaTheta2 = atan2(0.1, max(radiusinsidel,  radiusinsides));
	//int numSegments2 = angleSpan / deltaTheta2;
	//int widthresultin = round(ellipseArcLength(radiusinsidel,radiusinsides, angle - anglestart - angleSpan, angleSpan, angle, numSegments));


	//for (int i = 0; i < pointsonellipseArc.size(); ++i) {
	//	display.at<Vec3b>(pointsonellipseArc[i].y + y, pointsonellipseArc[i].x + x) = { 255,255,0 };
	//}



	if (heightresult < 1 || widthresult < 1) {
		return false;
	}
	ImageResult = cv::Mat(heightresult, pointsonellipseArc.size(), ImageInput.type());   //, Scalar(0)
	InsEllipse ellipseoutside(x, y, radiusoutsidel, radiusoutsides, angle);
	InsEllipse ellipseinside(x, y, radiusinsidel, radiusinsides, angle);
	//
	int pointsonellipseArcsize = pointsonellipseArc.size();
	//

	bool returnFlag = true;
omp_set_num_threads(4);
#pragma omp parallel for shared(returnFlag)
	for (int c = 0; c < pointsonellipseArcsize; c++) {
		//
		float middlex_col = pointsonellipseArc[c].x;
		float middley_col = pointsonellipseArc[c].y;
		//
		double angle__ = std::atan2(middley_col, middlex_col);
		//
		cv::Point2d pout;
		getPointOnEllipse(ellipseoutside, angle__, pout.x, pout.y);
		cv::Point2d pin;
		getPointOnEllipse(ellipseinside, angle__, pin.x, pin.y);
		//
		for (int r = 0; r < heightresult; r++) {
			int srcCol = round(pout.x - 1.0*(pout.x - pin.x) / heightresult * r);
			int	srcRow = round(pout.y - 1.0*(pout.y - pin.y) / heightresult * r);
			//
			if (srcCol<0 || srcCol>width - 1 ||
				srcRow<0 || srcRow>height - 1) {
                   #pragma omp critical  // 使用 critical 来安全地修改共享变量
					{
						returnFlag = false;
					}
					continue;
			}
			//【双线性插值】
			////[1]
			if (this->m_iInterpolation_type == 0) {
				ImageResult.at<uchar>(r, c) = BilinearInterpolation_uchar(ImageInput, srcCol, srcRow);
			}
			else {
				ImageResult.at<uchar>(r, c) = ImageInput.at<uchar>(srcRow, srcCol);
			}

		}
	}
	//
	if (returnFlag == false) {
		ImageResult = cv::Mat(0, 0, ImageInput.type(), cv::Scalar(0));
		//
		return false;
	}
	////
	if (abs(this->m_dscalining_x - 1.0) < 1e-3 && abs(this->m_dscalining_y - 1.0) < 1e-3) {

	}
	else {

		cv::resize(ImageResult, ImageResult, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
	}
	//
	return true;
}





bool circularUnwrappingTool::ellipsearcUnwrappingToolRun_16grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection ellipsearc) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//if (abs(circular.radiusl - circular.radiuss) > 1e-10) {
	//	return false;
	//}
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	double x = ellipsearc.x;
	double y = ellipsearc.y;
	double radiusinsidel, radiusoutsidel;
	double radiusinsides, radiusoutsides;
	if (ellipsearc.radiusspan > 1) {
		radiusoutsidel = ellipsearc.radiusl*ellipsearc.radiusspan;
		radiusinsidel = ellipsearc.radiusl;
		//
		radiusoutsides = ellipsearc.radiuss*ellipsearc.radiusspan;
		radiusinsides = ellipsearc.radiuss;
	}
	else {
		radiusoutsidel = ellipsearc.radiusl;
		radiusinsidel = ellipsearc.radiusl*ellipsearc.radiusspan;
		//
		radiusoutsides = ellipsearc.radiuss;
		radiusinsides = ellipsearc.radiuss*ellipsearc.radiusspan;
	}
	double anglestart = -ellipsearc.angleStart;
	double angleSpan = -ellipsearc.angleSpan;
	if (angleSpan < 0) {
		anglestart = anglestart + angleSpan;
		angleSpan *= -1;
	}
	double angle = ellipsearc.angle;



	//获取当前椭圆环最大的半长轴和最小的半长轴
	double maxhalfradius, minhalfradius;
	if (angleSpan > PI - 1e-10) {
		maxhalfradius = radiusoutsides - radiusinsides;
		minhalfradius = radiusoutsidel - radiusinsidel;
	}
	else {
		vector<double> halfradiuses;
		//anglestart时的半长轴
		halfradiuses.push_back(getRadiusAtAngle(angle, radiusoutsides, radiusoutsidel, angle - anglestart) - getRadiusAtAngle(angle, radiusinsides, radiusinsidel, angle - anglestart));
		//angleend时的半长轴
		halfradiuses.push_back(getRadiusAtAngle(angle, radiusoutsides, radiusoutsidel, angle - anglestart - angleSpan) - getRadiusAtAngle(angle, radiusinsides, radiusinsidel, angle - anglestart - angleSpan));
		//angle途经的半长轴
		double twoPI_anglestart = normalizeAngle_2PI(angle - anglestart - angleSpan);
		double twoPI_anglel_0 = normalizeAngle_2PI(angle);
		double twoPI_anglel_1 = normalizeAngle_2PI(angle + PI);
		double twoPI_angles_0 = normalizeAngle_2PI(angle + halfPI);
		double twoPI_angles_1 = normalizeAngle_2PI(angle + halfPI + PI);
# define ACCURACY 1e-4
		if ((twoPI_anglel_0 > twoPI_anglestart - Accurateness && twoPI_anglel_0 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_anglel_0 > -ACCURACY && twoPI_anglel_0 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsidel - radiusinsidel);
		}
		if ((twoPI_anglel_1 > twoPI_anglestart - ACCURACY && twoPI_anglel_1 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_anglel_1 > -ACCURACY && twoPI_anglel_1 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsidel - radiusinsidel);
		}
		if ((twoPI_angles_0 > twoPI_anglestart - ACCURACY && twoPI_angles_0 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_angles_0 > -ACCURACY && twoPI_angles_0 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsides - radiusinsides);

		}
		if ((twoPI_angles_1 > twoPI_anglestart - ACCURACY && twoPI_angles_1 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_angles_1 > -ACCURACY && twoPI_angles_1 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsides - radiusinsides);
		}
		//
		maxhalfradius = *max_element(halfradiuses.begin(), halfradiuses.end());
		minhalfradius = *min_element(halfradiuses.begin(), halfradiuses.end());
	}


	//
	int heightresult = round(0.5*(maxhalfradius + minhalfradius));
	//
	double deltaTheta = atan2(0.15, max(0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides)));
	int numSegments = angleSpan / deltaTheta;
	//

	vector<cv::Point2f> pointsonellipseArc;
	int widthresult = round(ellipseArcLength(pointsonellipseArc, 0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides), angle - anglestart - angleSpan, angleSpan, angle, numSegments));



	if (heightresult < 1 || widthresult < 1) {
		return false;
	}
	ImageResult = cv::Mat(heightresult, pointsonellipseArc.size(), ImageInput.type(), cv::Scalar(0));
	InsEllipse ellipseoutside(x, y, radiusoutsidel, radiusoutsides, angle);
	InsEllipse ellipseinside(x, y, radiusinsidel, radiusinsides, angle);
	//
	int pointsonellipseArcsize = pointsonellipseArc.size();
	//
	bool returnFlag = true;
omp_set_num_threads(4);
#pragma omp parallel for shared(returnFlag)
	for (int c = 0; c < pointsonellipseArcsize; c++) {
		//
		float middlex_col = pointsonellipseArc[c].x;
		float middley_col = pointsonellipseArc[c].y;
		//
		double angle__ = std::atan2(middley_col, middlex_col);
		//
		cv::Point2d pout;
		getPointOnEllipse(ellipseoutside, angle__, pout.x, pout.y);
		cv::Point2d pin;
		getPointOnEllipse(ellipseinside, angle__, pin.x, pin.y);
		//
		for (int r = 0; r < heightresult; r++) {
			int srcCol = round(pout.x - 1.0*(pout.x - pin.x) / heightresult * r);
			int	srcRow = round(pout.y - 1.0*(pout.y - pin.y) / heightresult * r);
			//
			if (srcCol<0 || srcCol>width - 1 ||
				srcRow<0 || srcRow>height - 1) {
                    #pragma omp critical  // 使用 critical 来安全地修改共享变量
					{
						returnFlag = false;
					}
					continue;
			}
			//【双线性插值】
			////[1]
			if (this->m_iInterpolation_type==0) {
				ImageResult.at<ushort>(r, c) = BilinearInterpolation_ushort(ImageInput, srcCol, srcRow);
			}
			else {
				ImageResult.at<ushort>(r, c) = ImageInput.at<ushort>(srcRow, srcCol);
			}

		}
	}
	//
	if (returnFlag == false) {
		ImageResult = cv::Mat(0, 0, ImageInput.type(), cv::Scalar(0));
		//
		return false;
	}
	////
	if (abs(this->m_dscalining_x - 1.0) < 1e-3 && abs(this->m_dscalining_y - 1.0) < 1e-3) {

	}
	else {

		cv::resize(ImageResult, ImageResult, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
	}
	return true;
}











bool circularUnwrappingTool::ellipsearcUnwrappingToolRun_16range(cv::Mat& ImageInput, cv::Mat& ImageInputMask, cv::Mat& ImageResult, cv::Mat& ImageResultMask, InsEllipticalAnnulusSection ellipsearc) {
	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//if (abs(circular.radiusl - circular.radiuss) > 1e-10) {
	//	return false;
	//}
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	double x = ellipsearc.x;
	double y = ellipsearc.y;
	double radiusinsidel, radiusoutsidel;
	double radiusinsides, radiusoutsides;
	if (ellipsearc.radiusspan > 1) {
		radiusoutsidel = ellipsearc.radiusl*ellipsearc.radiusspan;
		radiusinsidel = ellipsearc.radiusl;
		//
		radiusoutsides = ellipsearc.radiuss*ellipsearc.radiusspan;
		radiusinsides = ellipsearc.radiuss;
	}
	else {
		radiusoutsidel = ellipsearc.radiusl;
		radiusinsidel = ellipsearc.radiusl*ellipsearc.radiusspan;
		//
		radiusoutsides = ellipsearc.radiuss;
		radiusinsides = ellipsearc.radiuss*ellipsearc.radiusspan;
	}
	double anglestart = -ellipsearc.angleStart;
	double angleSpan = -ellipsearc.angleSpan;
	if (angleSpan < 0) {
		anglestart = anglestart + angleSpan;
		angleSpan *= -1;
	}
	double angle = ellipsearc.angle;



	//获取当前椭圆环最大的半长轴和最小的半长轴
	double maxhalfradius, minhalfradius;
	if (angleSpan > PI - 1e-10) {
		maxhalfradius = radiusoutsides - radiusinsides;
		minhalfradius = radiusoutsidel - radiusinsidel;
	}
	else {
		vector<double> halfradiuses;
		//anglestart时的半长轴
		halfradiuses.push_back(getRadiusAtAngle(angle, radiusoutsides, radiusoutsidel, angle - anglestart) - getRadiusAtAngle(angle, radiusinsides, radiusinsidel, angle - anglestart));
		//angleend时的半长轴
		halfradiuses.push_back(getRadiusAtAngle(angle, radiusoutsides, radiusoutsidel, angle - anglestart - angleSpan) - getRadiusAtAngle(angle, radiusinsides, radiusinsidel, angle - anglestart - angleSpan));
		//angle途经的半长轴
		double twoPI_anglestart = normalizeAngle_2PI(angle - anglestart - angleSpan);
		double twoPI_anglel_0 = normalizeAngle_2PI(angle);
		double twoPI_anglel_1 = normalizeAngle_2PI(angle + PI);
		double twoPI_angles_0 = normalizeAngle_2PI(angle + halfPI);
		double twoPI_angles_1 = normalizeAngle_2PI(angle + halfPI + PI);
# define ACCURACY 1e-4
		if ((twoPI_anglel_0 > twoPI_anglestart - Accurateness && twoPI_anglel_0 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_anglel_0 > -ACCURACY && twoPI_anglel_0 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsidel - radiusinsidel);
		}
		if ((twoPI_anglel_1 > twoPI_anglestart - ACCURACY && twoPI_anglel_1 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_anglel_1 > -ACCURACY && twoPI_anglel_1 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsidel - radiusinsidel);
		}
		if ((twoPI_angles_0 > twoPI_anglestart - ACCURACY && twoPI_angles_0 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_angles_0 > -ACCURACY && twoPI_angles_0 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsides - radiusinsides);

		}
		if ((twoPI_angles_1 > twoPI_anglestart - ACCURACY && twoPI_angles_1 < twoPI_anglestart + angleSpan + ACCURACY) ||
			(twoPI_anglestart + angleSpan > twoPI && twoPI_angles_1 > -ACCURACY && twoPI_angles_1 < twoPI_anglestart + angleSpan - twoPI + ACCURACY)) {
			halfradiuses.push_back(radiusoutsides - radiusinsides);
		}
		//
		maxhalfradius = *max_element(halfradiuses.begin(), halfradiuses.end());
		minhalfradius = *min_element(halfradiuses.begin(), halfradiuses.end());
	}


	//
	int heightresult = round(0.5*(maxhalfradius + minhalfradius));
	//
	double deltaTheta = atan2(0.15, max(0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides)));
	int numSegments = angleSpan / deltaTheta;
	//

	vector<cv::Point2f> pointsonellipseArc;
	int widthresult = round(ellipseArcLength(pointsonellipseArc, 0.5*(radiusoutsidel + radiusinsidel), 0.5*(radiusoutsides + radiusinsides), angle - anglestart - angleSpan, angleSpan, angle, numSegments));



	if (heightresult < 1 || widthresult < 1) {
		return false;
	}
	ImageResult = cv::Mat(heightresult, pointsonellipseArc.size(), ImageInput.type(), cv::Scalar(0));
	ImageResultMask = cv::Mat(heightresult, pointsonellipseArc.size(),CV_8UC1, cv::Scalar(0));
	InsEllipse ellipseoutside(x, y, radiusoutsidel, radiusoutsides, angle);
	InsEllipse ellipseinside(x, y, radiusinsidel, radiusinsides, angle);
	//
	int pointsonellipseArcsize = pointsonellipseArc.size();
	//
	bool returnFlag = true;
omp_set_num_threads(4);
#pragma omp parallel for shared(returnFlag)
	for (int c = 0; c < pointsonellipseArcsize; c++) {
		//
		float middlex_col = pointsonellipseArc[c].x;
		float middley_col = pointsonellipseArc[c].y;
		//
		double angle__ = std::atan2(middley_col, middlex_col);
		//
		cv::Point2d pout;
		getPointOnEllipse(ellipseoutside, angle__, pout.x, pout.y);
		cv::Point2d pin;
		getPointOnEllipse(ellipseinside, angle__, pin.x, pin.y);
		//
		for (int r = 0; r < heightresult; r++) {
			int srcCol = round(pout.x - 1.0*(pout.x - pin.x) / heightresult * r);
			int	srcRow = round(pout.y - 1.0*(pout.y - pin.y) / heightresult * r);
			//
			if (srcCol<0 || srcCol>width - 1 ||
				srcRow<0 || srcRow>height - 1) {
                    #pragma omp critical  // 使用 critical 来安全地修改共享变量
					{
						returnFlag = false;
					}
					continue;
			}
			if (ImageInputMask.at<uchar>(srcRow, srcCol) == 0) {
				ImageResult.at<ushort>(r, c) =0;
				ImageResultMask.at<uchar>(r, c) = 0;
			}
			else {
				//【双线性插值】
				////[1]
				if (this->m_iInterpolation_type == 0) {
					ImageResult.at<ushort>(r, c) = BilinearInterpolation_ushort(ImageInput, srcCol, srcRow);
					ImageResultMask.at<uchar>(r, c) = 255;
				}
				else {
					ImageResult.at<ushort>(r, c) = ImageInput.at<ushort>(srcRow, srcCol);
					ImageResultMask.at<uchar>(r, c) = 255;

				}
			}

		}
	}
	//
	if (returnFlag == false) {
		ImageResult = cv::Mat(0, 0, ImageInput.type(), cv::Scalar(0));
		ImageResultMask = cv::Mat(0, 0, CV_8UC1, cv::Scalar(0));
		//
		return false;
	}
	////
	if (abs(this->m_dscalining_x-1.0)<1e-3 && abs(this->m_dscalining_y - 1.0) < 1e-3) {

	}
	else {

		cv::resize(ImageResult, ImageResult, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
		cv::resize(ImageResultMask, ImageResultMask, cv::Size(widthresult*this->m_dscalining_x, heightresult*this->m_dscalining_y), 0, 0, 0);
	}
	//
	return true;
}














double circularUnwrappingTool::getRadiusAtAngle(double ellipseangle, double ellipseRadiusL, double ellipseRadiusS, double angle) {
	// 计算半径
	double cosTerm = ellipseRadiusL * cos(angle - ellipseangle);
	double sinTerm = ellipseRadiusS * sin(angle - ellipseangle);
	//
	double result = (ellipseRadiusL * ellipseRadiusS) / sqrt(cosTerm * cosTerm + sinTerm * sinTerm);
	return result;
}

double circularUnwrappingTool::normalizeAngle_2PI(double angle) {
	angle = std::fmod(angle, twoPI);
	if (angle < Accurateness) {
		angle += PI * 2;
	}
	//
	return angle;
}

void circularUnwrappingTool::MapPoint_(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation) {
	double sinRotation = sin(Rotation);
	double cosRotation = cos(Rotation);
	//
	newx = x * cosRotation - y * sinRotation + TranslationX;
	newy = x * sinRotation + y * cosRotation + TranslationY;
}

void circularUnwrappingTool::getPointOnEllipse(InsEllipse ellipse, double theta, double& x, double& y) {
	// 将给定角度转换为椭圆的局部坐标系角度
	double localTheta = normalizeAngle_2PI(theta - ellipse.angle);

	// 计算在局部坐标系下的点的坐标
	//double x_prime = ellipse.RadiusL * cos(localTheta);
	//double y_prime = ellipse.RadiusS * sin(localTheta);

	double x_prime, y_prime;
	if (abs(localTheta - halfPI) < 1e-4) {
		x_prime = 0;
		y_prime = ellipse.RadiusS;
	}
	else if (abs(localTheta - halfPI * 3) < 1e-4) {
		x_prime = 0;
		y_prime = -ellipse.RadiusS;
	}
	else {
		double tanflocalTheta = tanf(localTheta);
		if (localTheta <halfPI || localTheta>halfPI * 3) {

			x_prime = (ellipse.RadiusL*ellipse.RadiusS) / sqrt(ellipse.RadiusS*ellipse.RadiusS + ellipse.RadiusL*ellipse.RadiusL*tanflocalTheta*tanflocalTheta);
			y_prime = x_prime * tanflocalTheta;
		}
		else {

			x_prime = -(ellipse.RadiusL*ellipse.RadiusS) / sqrt(ellipse.RadiusS*ellipse.RadiusS + ellipse.RadiusL*ellipse.RadiusL*tanflocalTheta*tanflocalTheta);
			y_prime = x_prime * tanflocalTheta;
		}
	}

	//// 将局部坐标系下的点转换回全局坐标系
	//x = ellipse.Center.x + x_prime * cos(ellipse.angle) - y_prime * sin(ellipse.angle);
	//y = ellipse.Center.y + x_prime * sin(ellipse.angle) + y_prime * cos(ellipse.angle);
	MapPoint_(x_prime, y_prime, x, y, ellipse.Center.x, ellipse.Center.y, ellipse.angle);
	return;
}

double circularUnwrappingTool::ellipseArcLength(vector<cv::Point2f>& pointsonellipseArc, double a, double b, double angleStart, double angleSpan, double ellipseRotation, int numSegments) {

	
	double deltaTheta = angleSpan / numSegments;
	double arcLength = 0.0;
	double arcLength_temp = 0.0;
	//
	pointsonellipseArc.clear();
	//
	InsEllipse ellipse(0, 0, a, b, ellipseRotation);
	//
	double x2, y2;
	getPointOnEllipse(ellipse, angleStart, x2, y2);
	//
	pointsonellipseArc.emplace_back(x2, y2);
	//
	for (int i = 0; i < numSegments; ++i) {
		double x1 = x2;
		double y1 = y2;
		//旋转后的坐标计算
		double theta2 = angleStart + (i + 1) * deltaTheta;
		getPointOnEllipse(ellipse, theta2, x2, y2);
		//
		double segmentLength = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
		arcLength += segmentLength;
		arcLength_temp += segmentLength;
		//
		if (i == numSegments - 1) {
			pointsonellipseArc.emplace_back(x2, y2);
			continue;
		}
		//
		if (arcLength_temp >= 1.0) {
			pointsonellipseArc.emplace_back(x2, y2);
			arcLength_temp = 0;
			continue;
		}
	}
	return arcLength;
}

double circularUnwrappingTool::ellipseArcLength(double a, double b, double angleStart, double angleSpan, double ellipseRotation, int numSegments) {

	////1.
	double deltaTheta = angleSpan / numSegments;
	double arcLength = 0.0;
	//
	InsEllipse ellipse(0, 0, a, b, ellipseRotation);
	//
	double x2, y2;
	getPointOnEllipse(ellipse, angleStart, x2, y2);
	//
	for (int i = 0; i < numSegments; ++i) {
		// 旋转后的坐标计算
		double x1 = x2;
		double y1 = y2;
		//
		double theta2 = angleStart + (i + 1) * deltaTheta;
		getPointOnEllipse(ellipse, theta2, x2, y2);
		double segmentLength = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
		arcLength += segmentLength;
	}

	return arcLength;
}

void circularUnwrappingTool::GetSegmentPoints(std::vector<cv::Point>& linePixels, const cv::Point2f& start, const cv::Point2f& end) {
	double dx = end.x - start.x;
	double dy = end.y - start.y;
	double steps = max(std::abs(dx), std::abs(dy));

	double xIncrement = dx / steps;
	double yIncrement = dy / steps;

	for (double t = 0.0; t <= steps; t += 1.0) {
		double x = start.x + t * xIncrement;
		double y = start.y + t * yIncrement;
		linePixels.emplace_back(x, y);
	}
}

vector<cv::Point> circularUnwrappingTool::ellipseArcLength_pixels(double a, double b, double angleStart, double angleSpan, double ellipseRotation, int numSegments) {

	////【实现1】
	//vector<cv::Point2f> pointsonellipseArc__;
	//double deltaTheta = angleSpan / numSegments;
	//double arcLength = 0.0;
	//for (int i = 0; i <= numSegments; ++i) {
	//	double theta1 = angleStart + i * deltaTheta;
	//	// 旋转后的坐标计算
	//	double x1, y1;
	//	getPointOnEllipse(InsEllipse(0, 0, a, b, ellipseRotation), theta1, x1, y1);
	//	//
	//	if (pointsonellipseArc__.size() == 0) {
	//		pointsonellipseArc__.emplace_back(round(x1), round(y1));
	//	}
	//	else if ((round(y1) !=pointsonellipseArc__.back().y && round(x1) != pointsonellipseArc__.back().x)) {
	//		pointsonellipseArc__.emplace_back(round(x1), round(y1));
	//	}
	//}
	////
	//vector<cv::Point> pointsonellipseArc;
	//for (int i = 0; i < pointsonellipseArc__.size()-1; ++i) {
	//	GetSegmentPoints(pointsonellipseArc, pointsonellipseArc__[i], pointsonellipseArc__[i + 1]);
	//}
 //   //
	//auto last = std::unique(pointsonellipseArc.begin(), pointsonellipseArc.end());
	//pointsonellipseArc.erase(last, pointsonellipseArc.end());
	////
	//return pointsonellipseArc;



	//【实现2】
	if (numSegments == -1) {
		////1.
		//double arclengthtemp = ellipseArcLength(a, b, angleStart, angleSpan, ellipseRotation, 100);
		//numSegments = round(arclengthtemp)*3;

		//2.长轴前后处，移动周长1对应多大的角度，这个角度就是步长
		double deltaTheta = atan2(0.1, max(a, b));
		numSegments = angleSpan / deltaTheta;
	}
	//
	vector<cv::Point> pointsonellipseArc;
	double deltaTheta = angleSpan / numSegments;
	double arcLength = 0.0;
	for (int i = 0; i <= numSegments; ++i) {
		double theta1 = angleStart + i * deltaTheta;
		// 旋转后的坐标计算
		double x1, y1;
		getPointOnEllipse(InsEllipse(0, 0, a, b, ellipseRotation), theta1, x1, y1);
		//
		if (pointsonellipseArc.size() == 0) {
			pointsonellipseArc.emplace_back(floor(x1), floor(y1));
		}
		else if ((floor(y1) != pointsonellipseArc.back().y || floor(x1) != pointsonellipseArc.back().x)) {
			pointsonellipseArc.emplace_back(floor(x1), floor(y1));
		}
	}
	//
	auto last = std::unique(pointsonellipseArc.begin(), pointsonellipseArc.end());
	pointsonellipseArc.erase(last, pointsonellipseArc.end());
	//
	return pointsonellipseArc;

}











// 双线性插值函数，用于从原图获取像素值
double circularUnwrappingTool::BilinearInterpolation_uchar(const cv::Mat& image, double x, double y) {
	int x1 = static_cast<int>(std::floor(x));
	int y1 = static_cast<int>(std::floor(y));
	int x2 = x1 + 1;
	int y2 = y1 + 1;

	// 获取图像的宽高
	int width = image.cols;
	int height = image.rows;

	// 判断边界，确保索引在图像范围内
	x1 = std::max(0, std::min(x1, width - 1));
	y1 = std::max(0, std::min(y1, height - 1));
	x2 = std::max(0, std::min(x2, width - 1));
	y2 = std::max(0, std::min(y2, height - 1));

	double dx = x - x1;
	double dy = y - y1;

	// 读取四个邻近像素值
	uchar f11 = image.at<uchar>(y1, x1);
	uchar f12 = (y2 < height) ? image.at<uchar>(y2, x1) : f11;
	uchar f21 = (x2 < width) ? image.at<uchar>(y1, x2) : f11;
	uchar f22 = (x2 < width && y2 < height) ? image.at<uchar>(y2, x2) : f11;

	// 计算插值结果
	return f11 * (1 - dx) * (1 - dy) + f21 * dx * (1 - dy) + f12 * (1 - dx) * dy + f22 * dx * dy;
}




double circularUnwrappingTool::BilinearInterpolation_ushort(const cv::Mat& image, double x, double y) {
	int x1 = static_cast<int>(std::floor(x));
	int y1 = static_cast<int>(std::floor(y));
	int x2 = x1 + 1;
	int y2 = y1 + 1;

	// 获取图像的宽高
	int width = image.cols;
	int height = image.rows;

	// 判断边界，确保索引在图像范围内
	x1 = std::max(0, std::min(x1, width - 1));
	y1 = std::max(0, std::min(y1, height - 1));
	x2 = std::max(0, std::min(x2, width - 1));
	y2 = std::max(0, std::min(y2, height - 1));

	double dx = x - x1;
	double dy = y - y1;

	// 读取四个邻近像素值
	ushort f11 = image.at<ushort>(y1, x1);
	ushort f12 = (y2 < height) ? image.at<ushort>(y2, x1) : f11;
	ushort f21 = (x2 < width) ? image.at<ushort>(y1, x2) : f11;
	ushort f22 = (x2 < width && y2 < height) ? image.at<ushort>(y2, x2) : f11;

	// 计算插值结果
	return f11 * (1 - dx) * (1 - dy) + f21 * dx * (1 - dy) + f12 * (1 - dx) * dy + f22 * dx * dy;
}
