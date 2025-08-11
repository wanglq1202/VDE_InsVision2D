#include"pch.h"
#include"MetrologyLineIns3D.h"


MetrologyLine3DIns::MetrologyLine3DIns() {
	this->m_dDistanceToleranceFitting = 1.0;
	this->m_nMaxiterationsFitting = 1000;
	//
	this->ifimagein = 0;
	this->ifplanein = 0;
	this->iflinein = 0;
	this->ifpointsin = 0;
}


bool MetrologyLine3DIns::set_parameters(ParamNamesFindLine3D_Ins ParamNamesFindLine) {
	this->m_dDistanceToleranceFitting = ParamNamesFindLine.DistanceTolerance;
	this->m_nMaxiterationsFitting = ParamNamesFindLine.Maxiterations;
	this->m_ninputflag = ParamNamesFindLine.inputflag;
	this->m_ncountZflag = ParamNamesFindLine.countZflag;
	//
	return true;
}




bool MetrologyLine3DIns::set_image(cv::Mat& inputimage, cv::Mat& inputmaskimage) {
	if (inputimage.cols == 0 ||
		inputimage.rows == 0 ||
		inputimage.rows != inputmaskimage.rows ||
		inputimage.cols != inputmaskimage.cols ||
		inputimage.type() != CV_16UC1 ||
		inputmaskimage.type() != CV_8UC1) {
		//
		this->InputImage = cv::Mat(0,0, CV_16UC1);
		this->InputMaskImage = cv::Mat(0, 0, CV_8UC1);
		this->ifimagein = 0;
		return false;
	}
	//
	this->InputImage = inputimage;
	this->InputMaskImage = inputmaskimage;
	this->ifimagein = 1;
	return true;
}



bool MetrologyLine3DIns::set_plane(InsPlane3D& inputplane) {
	this->InputPlane = inputplane;
	this->ifplanein = 1;
	return true;
}



bool MetrologyLine3DIns::set_line(InsLineSegment& inputline) {
	this->InputLine = inputline;
	this->iflinein = 1;
	return true;
}



bool MetrologyLine3DIns::set_points(vector<cv::Point2d>& inputpoints) {
	if (inputpoints.size()<2) {
		//
		this->InputPoints.clear();
		this->ifpointsin = 0;
		return false;
	}
	//
	this->InputPoints = inputpoints;
	this->ifpointsin = 1;
	//
	return true;
}


// 计算点到直线的距离
double pointToLineDistance(const cv::Point3d& point, const cv::Point3d& linePoint1, const cv::Point3d& linePoint2) {
	cv::Point3d lineVec = linePoint2 - linePoint1;
	cv::Point3d pointVec = point - linePoint1;
	cv::Point3d crossProduct = lineVec.cross(pointVec);
	double distance = cv::norm(crossProduct) / cv::norm(lineVec);
	return distance;
}



// RANSAC 拟合三维直线
bool ransacLineFit3D(const std::vector<cv::Point3d>& points, int max_iterations, double distance_threshold,
	cv::Point3d& bestPoint1, cv::Point3d& bestPoint2) {
	int num_points = points.size();
	if (num_points < 2) {
		return false;
	}

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, num_points - 1);

	double best_error = std::numeric_limits<double>::max();

	for (int i = 0; i < max_iterations; ++i) {
		// 随机选择两个点
		int idx1 = dis(gen);
		int idx2 = dis(gen);
		while (idx1 == idx2) {
			idx2 = dis(gen);
		}

		const cv::Point3d& point1 = points[idx1];
		const cv::Point3d& point2 = points[idx2];

		// 计算误差
		double total_error = 0.0;
		for (const auto& point : points) {
			double distance = pointToLineDistance(point, point1, point2);
			if (distance <= distance_threshold) {
				total_error += distance;
			}
		}

		// 更新最佳直线
		if (total_error < best_error) {
			best_error = total_error;
			bestPoint1 = point1;
			bestPoint2 = point2;
		}
	}
	//
	return true;
}

bool  MetrologyLine3DIns::run(InsLine3D& lineresult) {
	if ((this->m_ninputflag == 0 && this->ifpointsin==0)||
		(this->m_ninputflag != 0 && this->iflinein == 0) ||
		(this->m_ncountZflag == 0 && this->ifimagein == 0) ||
		(this->m_ncountZflag != 0 && this->ifplanein == 0)) {
		//
		this->ifimagein = 0;
		this->ifplanein = 0;
		this->iflinein = 0;
		this->ifpointsin = 0;
		return false;
	}
	//【1】获取二维直线上的点
	if (this->m_ninputflag) {
		std::vector<cv::Point> linePixels;
		GetSegmentPoints(linePixels, this->InputLine.start, this->InputLine.end);
		//
		this->InputPoints.clear();
		for (int i = 0; i < linePixels.size();i++) {
			this->InputPoints.emplace_back(linePixels[i].x, linePixels[i].y);
		}
	}
	if (this->InputPoints.size()<2) {
		this->ifimagein = 0;
		this->ifplanein = 0;
		this->iflinein = 0;
		this->ifpointsin = 0;
		return false;
	}
	//【2】获取待拟合的3D点集
	vector<cv::Point3d> points;
	if (this->m_ncountZflag == 0) {
		//16range图
		int height = this->InputMaskImage.rows;
		int width = this->InputMaskImage.cols;
		//
		for (int i = 0; i < this->InputPoints.size(); i++) {
			if (this->InputPoints[i].x<0 ||
				this->InputPoints[i].x >= width || 
				this->InputPoints[i].y < 0 || 
				this->InputPoints[i].y >= height ) {
				continue;
			}
			if (this->InputMaskImage.at<uchar>(this->InputPoints[i])!=0) {
				points.emplace_back(this->InputPoints[i].x, this->InputPoints[i].y, this->InputImage.at<ushort>(this->InputPoints[i]));
			}
		}
	}
	else {
		//平面方程
		for (int i = 0; i < this->InputPoints.size(); i++) {
			double Z;
			if (this->InputPlane.getZ(this->InputPoints[i].x, this->InputPoints[i].y, Z)) {
				points.emplace_back(this->InputPoints[i].x, this->InputPoints[i].y, Z);
			}
		}
	}
	if (points.size() < 2) {
		this->ifimagein = 0;
		this->ifplanein = 0;
		this->iflinein = 0;
		this->ifpointsin = 0;
		return false;
	}
	//【3】拟合三维直线
	cv::Point3d bestPoint1, bestPoint2;
	if (ransacLineFit3D(points, this->m_nMaxiterationsFitting, this->m_dDistanceToleranceFitting, bestPoint1, bestPoint2)) {
		lineresult = InsLine3D(bestPoint1, bestPoint2,1);
		//
		this->ifimagein = 0;
		this->ifplanein = 0;
		this->iflinein = 0;
		this->ifpointsin = 0;
		return true;
	}
	else {

		this->ifimagein = 0;
		this->ifplanein = 0;
		this->iflinein = 0;
		this->ifpointsin = 0;
		return false;
	}
	//
	this->ifimagein = 0;
	this->ifplanein = 0;
	this->iflinein = 0;
	this->ifpointsin = 0;
	return true;
}