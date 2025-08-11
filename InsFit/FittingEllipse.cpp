#include"pch.h"
#include"FittingEllipse.h"
#include <Eigen/Dense>
#include <Eigen/Core>
#include <Eigen/SVD>
#include <Eigen/Cholesky>
#include <Eigen/IterativeLinearSolvers>
#include <Eigen/Sparse>
#include"distancepointellipse.h"
using namespace Eigen;






namespace sac
{

	vector<InsRectangleAffine> FittingEllipse::testEllipse2dMulti(vector<cv::Point2f> points, vector < vector<cv::Point2f>>& PointWithins)
	{

		//【0】
		cv::RotatedRect rect = cv::minAreaRect(points);


		//【1】
		vector<InsRectangleAffine> ellipses;


		//【2】
		std::vector<sac::Point2D> pCloud2D;
		for (int i = 0; i < points.size(); i++)
		{
			pCloud2D.push_back(sac::Point2D(points[i].x, points[i].y));
		}

		//【3】		
		sac::FittingEllipse ellipse2D;
		std::vector<int> inliers;
		sac::ModelCoefficient parameter;
		ellipse2D.setDistanceThreshold(m_dthresholdFitting);
		ellipse2D.setMaxIterations(m_nMaxiterations);
		ellipse2D.setSpecficAxisLength(max(rect.size.width, rect.size.height) / 2,
			min(rect.size.width, rect.size.height) / 2,
			min(rect.size.width, rect.size.height) / max(rect.size.width, rect.size.height));   //lAxis, sAxis, ratioThld


		//【4】
		PointWithins.clear();
		while (pCloud2D.size() > 5)
		{
			vector<cv::Point2f> withpoint;
			//[1]
			ellipse2D.setInputCloud(pCloud2D);
			ellipse2D.computeModel(withpoint);
			ellipse2D.getInliers(inliers);
			ellipse2D.getModelCoefficients(parameter);
			if (inliers.size() < pCloud2D.size()*0.8)
				break;


			//[2]
			cv::Point2f ellipseCenter;
			ellipseCenter.x = (float)parameter.modelParam[0];
			ellipseCenter.y = (float)parameter.modelParam[1];
			cv::Size2f ellipseSize;
			ellipseSize.width = (float)parameter.modelParam[2] * 2;
			ellipseSize.height = (float)parameter.modelParam[3] * 2;
			float ellipseAngle = (float)parameter.modelParam[4];


			//[3]
			ellipses.push_back(InsRectangleAffine(ellipseCenter, ellipseSize, DEG2RAD(ellipseAngle)));
			//
			PointWithins.push_back(withpoint);
			ellipse2D.removeInliders(pCloud2D, inliers);

		}

		return ellipses;
	}


	vector<InsRectangleAffine> FittingEllipse::testEllipse2dMulti(vector<cv::Point2f> points)
	{

		//【0】
		cv::RotatedRect rect = cv::minAreaRect(points);


		//【1】
		vector<InsRectangleAffine> ellipses;


		//【2】
		std::vector<sac::Point2D> pCloud2D;
		for (int i = 0; i < points.size(); i++)
		{
			pCloud2D.push_back(sac::Point2D(points[i].x, points[i].y));
		}

		//【3】
		sac::FittingEllipse ellipse2D;
		std::vector<int> inliers;
		sac::ModelCoefficient parameter;
		ellipse2D.setDistanceThreshold(this->m_dthresholdFitting);
		ellipse2D.setMaxIterations(this->m_nMaxiterations);
		ellipse2D.setSpecficAxisLength(max(rect.size.width, rect.size.height) / 2,
			min(rect.size.width, rect.size.height) / 2,
			min(rect.size.width, rect.size.height) / max(rect.size.width, rect.size.height));   //lAxis, sAxis, ratioThld


		//【4】
		while (pCloud2D.size() > 5)
		{
			//[1]
			ellipse2D.setInputCloud(pCloud2D);
			ellipse2D.computeModel();
			ellipse2D.getInliers(inliers);
			ellipse2D.getModelCoefficients(parameter);
			if (inliers.size() < pCloud2D.size()*0.1)
				break;


			//[2]
			cv::Point2d ellipseCenter;
			ellipseCenter.x = (float)parameter.modelParam[0];
			ellipseCenter.y = (float)parameter.modelParam[1];
			cv::Size2f ellipseSize;
			ellipseSize.width = (float)parameter.modelParam[2] * 2;
			ellipseSize.height = (float)parameter.modelParam[3] * 2;
			float ellipseAngle = (float)parameter.modelParam[4];


			//[3]
			ellipses.push_back(InsRectangleAffine(ellipseCenter, ellipseSize, DEG2RAD(ellipseAngle)));
			ellipse2D.removeInliders(pCloud2D, inliers);
		}

		return ellipses;
	}

	std::vector<InsRectangleAffine> FittingEllipse::testEllipse2dMulti(vector<cv::Point2f> points, double lAxis, double sAxis, double ratioThld) {

		//【1】
		vector<InsRectangleAffine> ellipses;


		//【2】
		std::vector<sac::Point2D> pCloud2D;
		for (int i = 0; i < points.size(); i++)
		{
			pCloud2D.push_back(sac::Point2D(points[i].x, points[i].y));
		}

		//【3】
		sac::FittingEllipse ellipse2D;
		std::vector<int> inliers;
		sac::ModelCoefficient parameter;
		ellipse2D.setDistanceThreshold(10);
		ellipse2D.setMaxIterations(2500);
		ellipse2D.setSpecficAxisLength(lAxis, sAxis, ratioThld);   //lAxis, sAxis, ratioThld


		//【4】
		while (pCloud2D.size() > 5)
		{
			//[1]
			ellipse2D.setInputCloud(pCloud2D);
			ellipse2D.computeModel();
			ellipse2D.getInliers(inliers);
			ellipse2D.getModelCoefficients(parameter);
			if (inliers.size() < pCloud2D.size())
				break;


			//[2]
			cv::Point2d ellipseCenter;
			ellipseCenter.x = (float)parameter.modelParam[0];
			ellipseCenter.y = (float)parameter.modelParam[1];
			cv::Size2f ellipseSize;
			ellipseSize.width = (float)parameter.modelParam[2] * 2;
			ellipseSize.height = (float)parameter.modelParam[3] * 2;
			float ellipseAngle = (float)parameter.modelParam[4];


			//[3]
			ellipses.push_back(InsRectangleAffine(ellipseCenter, ellipseSize, DEG2RAD(ellipseAngle)));
			ellipse2D.removeInliders(pCloud2D, inliers);
		}

		return ellipses;
	}



	FittingEllipse::FittingEllipse(const PointCloud &cloud, double threshold, int max_iterations) :RansacModel(cloud, threshold, max_iterations)
	{
		spLAxis = 0;
		spSAxis = 0;
		spAngle = 0;
		spRatio = 0.2;
		m_dAvgError = -1;
		m_nMaxiterations = max_iterations;
		m_dthresholdFitting = threshold;
		m_nMissingPoints = -1;
		m_nFittingType = 0;
	}

	FittingEllipse::FittingEllipse(const PointCloud &cloud, const std::vector<int> &indices, double threshold, int max_iterations) :RansacModel
	(cloud, indices, threshold, max_iterations) {
		spLAxis = 0;
		spSAxis = 0;
		spAngle = 0;
		spRatio = 0.2;
		m_dAvgError = -1;
		m_nMaxiterations = max_iterations;
		m_dthresholdFitting = threshold;
		m_nMissingPoints = -1;
		m_nFittingType = 0;
	}

	FittingEllipse::FittingEllipse() {
		m_dAvgError = -1;
		m_nMaxiterations = 1000;
		m_dthresholdFitting = 10;
		m_nMissingPoints = -1;
		m_nFittingType = 0;
	}


	FittingEllipse::~FittingEllipse() {};



	bool FittingEllipse::isGoodSample(const std::vector<int> &samples) const
	{
		if (samples.size() != 5)
			return false;

		double aa[30] = { 0 };
		for (size_t i = 0; i < 5; i++)
		{
			double x = input_[samples[i]].x;
			double y = input_[samples[i]].y;
			aa[6 * i] = x * x;
			aa[6 * i + 1] = x * y;
			aa[6 * i + 2] = y * y;
			aa[6 * i + 3] = x;
			aa[6 * i + 4] = y;
			aa[6 * i + 5] = 1;
		}


		//原版本
		//CvMat A = cvMat(5, 6, CV_64F, aa);
		//CvMat* D = cvCreateMat(5, 6, CV_64F);
		//CvMat* U = cvCreateMat(5, 5, CV_64F);
		//CvMat* V = cvCreateMat(6, 6, CV_64F);
		//cvSVD(&A, D, U, V, CV_SVD_U_T);
		////
		////cv::Mat D1= cv::cvarrToMat(D).setTo(true);
		////cv::Mat U1 = cv::cvarrToMat(U).setTo(true);
		////cv::Mat V1 = cv::cvarrToMat(V).setTo(true);
		////
		//double V05 = cvmGet(V, 0, 5);
		//if (abs(V05) < 0.000001)
		//	return false;
		//double epA = 1;
		//double epB = cvmGet(V, 1, 5) / V05;
		//double epC = cvmGet(V, 2, 5) / V05;
		//double epD = cvmGet(V, 3, 5) / V05;
		//double epE = cvmGet(V, 4, 5) / V05;
		//double epF = cvmGet(V, 5, 5) / V05;
		//cvReleaseMat(&D);
		//cvReleaseMat(&U);
		//cvReleaseMat(&V);


		//新版本
		cv::Mat A = cv::Mat(5, 6, CV_64F, aa);
		cv::Mat D = cv::Mat::zeros(5, 6, CV_64F);
		cv::Mat U = cv::Mat::zeros(5, 5, CV_64F);
		cv::Mat V = cv::Mat::zeros(6, 6, CV_64F);
		cv::SVD::compute(A, D, U, V, 4);
		V = V.t();
		double V05 = V.at<double>(0, 5);
		if (abs(V05) < 0.000001)
			return false;
		double epA = 1;
		double epB = V.at<double>(1, 5) / V05;
		double epC = V.at<double>(2, 5) / V05;
		double epD = V.at<double>(3, 5) / V05;
		double epE = V.at<double>(4, 5) / V05;
		double epF = V.at<double>(5, 5) / V05;






		//ax^2 + bxy + cy^2 + dx + ey + f = 0;
		//     | 2a  b |                  |2a  b   d|
		//  if | b  2c |  >0  &&  (2a+2c) |b   2c  f|  < 0
		//   	                          |d   f  2g|
		// a,b,c,d,e,f is a ellipse
		double thres1 = 4 * epA * epC - epB * epB;
		double ellParam[9] = { 2 * epA, epB, epD, epB, 2 * epC, epE, epD, epE, 2 * epF };




		//CvMat ellParamMat = cvMat(3, 3, CV_64F, ellParam);		
		//double thres2 = cvDet(&ellParamMat)*(epA + epC);
		cv::Mat ellParamMat = cv::Mat(3, 3, CV_64F, ellParam);
		double thres2 = cv::determinant(ellParamMat)*(epA + epC);




		if (thres1 <= 0 || thres2 >= 0)
			return false;

		return true;
	}

	bool FittingEllipse::computeModelCoefficients(const std::vector<int> &samples, ModelCoefficient &model_coefficient)
	{
		if (samples.size() != 5)
			return false;


		double aa[30] = { 0 };
		for (size_t i = 0; i < 5; i++)
		{
			double x = input_[samples[i]].x;
			double y = input_[samples[i]].y;
			aa[6 * i] = x * x;
			aa[6 * i + 1] = x * y;
			aa[6 * i + 2] = y * y;
			aa[6 * i + 3] = x;
			aa[6 * i + 4] = y;
			aa[6 * i + 5] = 1;
		}

		cv::Mat A = cv::Mat(5, 6, CV_64F, aa);
		cv::Mat D = cv::Mat::zeros(5, 6, CV_64F);
		cv::Mat U = cv::Mat::zeros(5, 5, CV_64F);
		cv::Mat V = cv::Mat::zeros(6, 6, CV_64F);
		cv::SVD::compute(A, D, U, V, 4);
		V = V.t();
		double V05 = V.at<double>(0, 5);
		if (abs(V05) < 0.000001)
			return false;
		double epA = 1;
		double epB = V.at<double>(1, 5) / V05;
		double epC = V.at<double>(2, 5) / V05;
		double epD = V.at<double>(3, 5) / V05;
		double epE = V.at<double>(4, 5) / V05;
		double epF = V.at<double>(5, 5) / V05;




		//ax^2 + bxy + cy^2 + dx + ey + f = 0;
		//     | 2a  b |                  |2a  b   d|
		//  if | b  2c |  >0  &&  (2a+2c) |b   2c  f|  < 0
		//   	                          |d   f  2g|
		// a,b,c,d,e,f is a ellipse
		double thres1 = 4 * epA * epC - epB * epB;
		double ellParam[9] = { 2 * epA, epB, epD, epB, 2 * epC, epE, epD, epE, 2 * epF };
		//
		cv::Mat ellParamMat = cv::Mat(3, 3, CV_64F, ellParam);
		double thres2 = cv::determinant(ellParamMat)*(epA + epC);



		if (thres1 <= 0 || thres2 >= 0)
			return false;

		double epX = (epB*epE - 2 * epC*epD) / (4 * epA*epC - epB * epB);
		double epY = (epB*epD - 2 * epA*epE) / (4 * epA*epC - epB * epB);

		double epAngle = 0;
		if (abs(epB) <= 0.0001&&epA < epC)
			epAngle = 0;
		else if (abs(epB) <= 0.0001&&epA > epC)
			epAngle = 90;
		else if (epA < epC)
			epAngle = 0.5*atan(epB / (epA - epC)) * 180 / 3.1415926;
		else epAngle = 90 + 0.5*atan(epB / (epA - epC)) * 180 / 3.1415926;

		double epTemp1 = epA * epX*epX + epC * epY*epY + epB * epX*epY - epF;
		double epTemp2 = epA + epC;
		double epTemp3 = sqrt((epA - epC)*(epA - epC) + epB * epB);
		double epSAxis = sqrt(2 * epTemp1 / (epTemp2 + epTemp3));
		double epLAxis = sqrt(2 * epTemp1 / (epTemp2 - epTemp3));

		if (spLAxis > 0.001&&abs(epLAxis - spLAxis) / spLAxis > spRatio)
			return false;

		if (spSAxis > 0.001&&abs(epSAxis - spSAxis) / spSAxis > spRatio)
			return false;

		if (spAngle > 0.001&&abs(epAngle - spAngle) / spAngle > spRatio)
			return false;

		model_coefficient.modelParam[0] = epX;
		model_coefficient.modelParam[1] = epY;
		model_coefficient.modelParam[2] = epLAxis;
		model_coefficient.modelParam[3] = epSAxis;
		model_coefficient.modelParam[4] = epAngle;

		return true;
	}



	int FittingEllipse::countWithinDistance(const ModelCoefficient model_coefficients, const double threshold)
	{
		double cx = model_coefficients.modelParam[0];
		double cy = model_coefficients.modelParam[1];
		double lA = model_coefficients.modelParam[2];
		double sA = model_coefficients.modelParam[3];
		double angle = model_coefficients.modelParam[4];

		double cA = sqrt(lA*lA - sA * sA);
		double f1x = cx - cA * cos(angle*3.141592653 / 180);
		double f1y = cy - cA * sin(angle*3.141592653 / 180);
		double f2x = cx + cA * cos(angle*3.141592653 / 180);
		double f2y = cy + cA * sin(angle*3.141592653 / 180);

		int count(0);
		Point2D cP(cx, cy), cf1(f1x, f1y), cf2(f2x, f2y);
		for (size_t i = 0; i < indices_.size(); i++)
		{
			Point2D iP = input_[indices_[i]];
			double fd1 = cf1.calDistance(iP);
			double fd2 = cf2.calDistance(iP);

			if (abs(fd1 + fd2 - 2 * lA) < threshold)
				count++;
		}
		return count;
	}

	int FittingEllipse::countWithinDistance(const ModelCoefficient model_coefficients, const double threshold, double& avgError)
	{
		avgError = 0;

		double cx = model_coefficients.modelParam[0];
		double cy = model_coefficients.modelParam[1];
		double lA = model_coefficients.modelParam[2];
		double sA = model_coefficients.modelParam[3];
		double angle = model_coefficients.modelParam[4];

		double cA = sqrt(lA*lA - sA * sA);
		double f1x = cx - cA * cos(angle*3.141592653 / 180);
		double f1y = cy - cA * sin(angle*3.141592653 / 180);
		double f2x = cx + cA * cos(angle*3.141592653 / 180);
		double f2y = cy + cA * sin(angle*3.141592653 / 180);

		int count(0);
		Point2D cP(cx, cy), cf1(f1x, f1y), cf2(f2x, f2y);
		for (size_t i = 0; i < indices_.size(); i++)
		{
			Point2D iP = input_[indices_[i]];
			double fd1 = cf1.calDistance(iP);
			double fd2 = cf2.calDistance(iP);

			double cerror = abs(fd1 + fd2 - 2 * lA);
			if (cerror < threshold)
			{
				count++;
				avgError += cerror;
			}
		}

		if (count > 0)
			avgError /= count;

		return count;
	}

	//获取参与拟合的内点
	void FittingEllipse::selectWithinDistance(const ModelCoefficient model_coefficients,
		const double threshold, std::vector<int> &inliers)
	{
		double cx = model_coefficients.modelParam[0];
		double cy = model_coefficients.modelParam[1];
		double lA = model_coefficients.modelParam[2];
		double sA = model_coefficients.modelParam[3];
		double angle = model_coefficients.modelParam[4];

		double cA = sqrt(lA*lA - sA * sA);

		double f1x = cx - cA * cos(angle*3.141592653 / 180);
		double f1y = cy - cA * sin(angle*3.141592653 / 180);
		double f2x = cx + cA * cos(angle*3.141592653 / 180);
		double f2y = cy + cA * sin(angle*3.141592653 / 180);


		inliers.resize(indices_.size());
		error_sqr_dists_.resize(indices_.size());
		int count(0);
		Point2D cP(cx, cy), cf1(f1x, f1y), cf2(f2x, f2y);
		for (size_t i = 0; i < indices_.size(); i++)
		{
			Point2D iP = input_[indices_[i]];

			double fd1 = cf1.calDistance(iP);
			double fd2 = cf2.calDistance(iP);

			if (abs(fd1 + fd2 - 2 * lA) < threshold)
			{
				inliers[count] = indices_[i];
				error_sqr_dists_[count] = abs(fd1 + fd2 - 2 * lA);
				count++;
			}
		}
		inliers.resize(count);
		inliers.resize(count);
	}


	bool FittingEllipse::computeModel()
	{
		//warn and exit if no threshold was set	
		assert(threshold_ != std::numeric_limits<double>::max());
		iterations_ = 0;
		int n_best_inliers_count = -INT_MAX;
		double log_probability = log(1.0 - probability_);
		double one_over_indices = 1 / static_cast<double>(getIndices().size());
		int n_inliers_count(0);
		int skipped_count = 0;
		const int max_skip = max_iterations_ * 10;
		ModelCoefficient model_coeff;
		std::vector<int> selection;
		while (iterations_ < max_iterations_ && skipped_count < max_skip)
		{
			getSamples(iterations_, selection);
			assert(selection.size() != 0);
			if (!computeModelCoefficients(selection, model_coeff))
			{
				++skipped_count;
				++iterations_;
				continue;
			}
			
			double cAvgError = 0;
			n_inliers_count = countWithinDistance(model_coeff, threshold_, cAvgError);
			if (n_inliers_count > n_best_inliers_count){
				n_best_inliers_count = n_inliers_count;
				model_ = selection;
				model_coefficients_ = model_coeff;
				m_dAvgError = cAvgError;
			}
			iterations_++;
			if (iterations_ > max_iterations_)
				break;
		}
		if (model_.size() == 0)
		{
			inliers_.clear();
			return false;
		}
		selectWithinDistance(model_coefficients_, threshold_, inliers_);
		return true;
	}
	


	//测试代码：选取匹配结果的标准从内点数最大改为距离误差最小
	bool FittingEllipse::computeModel(vector<cv::Point2f>& pointswithin)
	{
		//warn and exit if no threshold was set	
		assert(threshold_ != std::numeric_limits<double>::max());
		iterations_ = 0;
		//int n_best_inliers_count = -INT_MAX;
		double distErrorMin = 500;
		double log_probability = log(1.0 - probability_);
		double one_over_indices = 1 / static_cast<double>(getIndices().size());
		//
		int n_inliers_count(0);
		int skipped_count = 0;
		const int max_skip = max_iterations_ * 10;
		//
		ModelCoefficient model_coeff;
		std::vector<int> selection;
		while (iterations_ < max_iterations_ && skipped_count < max_skip)
		{
			getSamples(iterations_, selection);
			assert(selection.size() != 0);
			//
			if (!computeModelCoefficients(selection, model_coeff))
			{
				++skipped_count;
				++iterations_;
				continue;
			}
			//参与拟合的点数必须大于总点数的80%
			double cAvgError = 0;
			n_inliers_count = countWithinDistance(model_coeff, threshold_, cAvgError);
			if (n_inliers_count < shuffled_indices_.size()*0.9) {
				++skipped_count;
				++iterations_;
				continue;
			}
			//记录距离误差最小的拟合结果
			if (cAvgError < distErrorMin) {
				distErrorMin = cAvgError;
				model_ = selection;
				model_coefficients_ = model_coeff;
				m_dAvgError = cAvgError;
			}

			iterations_++;
			if (iterations_ > max_iterations_)
				break;
		}

		if (model_.size() == 0)
		{
			inliers_.clear();
			return false;
		}
		pointswithin.clear();
		selectWithinDistance(model_coefficients_, threshold_, inliers_, pointswithin);
		return true;
	}



	//获取参与拟合的内点[测试版：输出内点]
	void FittingEllipse::selectWithinDistance(const ModelCoefficient model_coefficients,
		const double threshold, std::vector<int> &inliers, std::vector<cv::Point2f> &pointsWithin)
	{
		double cx = model_coefficients.modelParam[0];
		double cy = model_coefficients.modelParam[1];
		double lA = model_coefficients.modelParam[2];
		double sA = model_coefficients.modelParam[3];
		double angle = model_coefficients.modelParam[4];

		double cA = sqrt(lA*lA - sA * sA);

		double f1x = cx - cA * cos(angle*3.141592653 / 180);
		double f1y = cy - cA * sin(angle*3.141592653 / 180);
		double f2x = cx + cA * cos(angle*3.141592653 / 180);
		double f2y = cy + cA * sin(angle*3.141592653 / 180);


		inliers.resize(indices_.size());
		error_sqr_dists_.resize(indices_.size());
		int count(0);
		Point2D cP(cx, cy), cf1(f1x, f1y), cf2(f2x, f2y);


		pointsWithin.clear();
		for (size_t i = 0; i < indices_.size(); i++)
		{
			Point2D iP = input_[indices_[i]];

			double fd1 = cf1.calDistance(iP);
			double fd2 = cf2.calDistance(iP);

			if (abs(fd1 + fd2 - 2 * lA) < threshold)
			{
				inliers[count] = indices_[i];
				error_sqr_dists_[count] = abs(fd1 + fd2 - 2 * lA);
				count++;
				pointsWithin.push_back(cv::Point2f(iP.x, iP.y));
			}
		}
		inliers.resize(count);
		inliers.resize(count);
	}


	void FittingEllipse::EllipseRansacFilter(vector<cv::Point2f>pdPoints, vector<cv::Point2f>& PointsWithin) {
		//
		vector<cv::Point2f> points;
		for (int i = 0; i < pdPoints.size(); i++) {
			points.push_back(cv::Point2f(pdPoints[i].x, pdPoints[i].y));
		}
		//
		vector <vector< cv::Point2f >> pointwiths;
		testEllipse2dMulti(points, pointwiths);
		PointsWithin.clear();
		if (pointwiths.size() > 0) {
			for (int i = 0; i < pointwiths[0].size(); i++) {
				PointsWithin.push_back(cv::Point2f(pointwiths[0][i].x, pointwiths[0][i].y));
			}
		}

	}


	void FittingEllipse::fittingEllipse(vector<cv::Point2f>pdPoints, InsRectangleAffine& rectEllipse) {
		//
		vector<cv::Point2f> points;
		for (int i = 0; i < pdPoints.size(); i++) {
			points.push_back(cv::Point2d(pdPoints[i].x, pdPoints[i].y));
		}
		if (pdPoints.size() < 3) {
			rectEllipse = InsRectangleAffine();
		}
		else {
			rectEllipse = byCVRotatedRect(cv::fitEllipse(points));
		}
	}


	void FittingEllipse::fittingEllipseAMS(vector<cv::Point2f>pdPoints, InsRectangleAffine& rectEllipse) {
		//
		vector<cv::Point2f> points;
		for (int i = 0; i < pdPoints.size(); i++) {
			points.push_back(cv::Point2d(pdPoints[i].x, pdPoints[i].y));
		}
		if (pdPoints.size() < 3) {
			rectEllipse = InsRectangleAffine();
		}
		else {
			rectEllipse = byCVRotatedRect(cv::fitEllipseAMS(points));
		}
	}
	void FittingEllipse::fittingEllipseDirect(vector<cv::Point2f>& pdPoints, InsRectangleAffine& rectEllipse) {
		//
		vector<cv::Point2f> points;
		for (int i = 0; i < pdPoints.size(); i++) {
			points.push_back(cv::Point2d(pdPoints[i].x, pdPoints[i].y));
		}
		if (pdPoints.size() < 3) {
			rectEllipse = InsRectangleAffine();
		}
		else {
			rectEllipse = byCVRotatedRect(cv::fitEllipseDirect(points));
		}
	}


	void FittingEllipse::fittingEllipseRansac(vector<cv::Point2f>pdPoints, InsRectangleAffine& rectEllipse)
	{
		//
		vector<cv::Point2f> points;
		for (int i = 0; i < pdPoints.size(); i++) {
			points.push_back(cv::Point2f(pdPoints[i].x, pdPoints[i].y));
		}
		//
		vector<InsRectangleAffine> ellipseresult = testEllipse2dMulti(points);
		if (ellipseresult.size() > 0) {
			rectEllipse = ellipseresult[0];
		}
		else {
			rectEllipse = InsRectangleAffine();
		}
	}









bool FittingEllipse::run() {
	return	run(ellipseresult);
}



double normalizeAngle_halfPI(double angle) {
	// 将角度映射到[-180, 180)范围内
	angle = std::fmod(angle + PI, 2 * PI);

	// 将角度映射到[-pi, pi)范围内
	if (angle < 0)
		angle += PI;
	else
		angle -= PI;
	//
	if (angle>0) {
		if (angle > abs(angle - PI)) {
			angle -= PI;
		}
	}
	else {
		if (abs(angle )> (angle + PI)) {
			angle += PI;
		}
	}
	//
	return angle;
}



bool FittingEllipse::fiterror() {
	IfOnEllipseresult.clear();
	Distances.clear();
	for (int i = 0; i < PointsInput.size(); i++) {
		IfOnEllipseresult.push_back(0);
		Distances.push_back(-1);
	}
	return false;
}


bool FittingEllipse::run(InsEllipse& ellipse) {
	int nSize = PointsInput.size() - 1;
	cv::Point2d Center = cv::Point2d(-1, -1);
	double Radius1 = -1;
	double Radius2 = -1;
	double angle = -1;
	//开始执行拟合
	IfOnEllipseresult.clear();
	for (int i = 0; i < PointsInput.size(); i++) {
		IfOnEllipseresult.push_back(0);
	}
	//
	if (this->m_nFittingType == 0) {
		//【1】丢失点数拟合
		vector<cv::Point2f> pointsused;
		bool fitflag = this->MissingPointsEllipseFilter(PointsInput, ellipse, pointsused);
		//
		if (fitflag==true) {
			for (int i = 0; i < PointsInput.size(); i++) {
				for (cv::Point2d point : pointsused) {
					if (insmathobject.distancepointpoint(point, PointsInput[i]) < 0.1) {
						IfOnEllipseresult[i] = 1;
					}
				}
			}
		}
		else {
			return fiterror();
		}
		
	}
	else if (this->m_nFittingType == 1) {
		//【2】强制保留五点的丢失点数拟合
		vector<cv::Point2f> pointsused;
		bool fitflag = this->MissingPointsEllipseFilter_ForceSave5Points(PointsInput, ellipse, pointsused);
		//
		if (fitflag == true) {
			for (int i = 0; i < PointsInput.size(); i++) {
				for (cv::Point2f point : pointsused) {
					if (insmathobject.distancepointpoint(point, PointsInput[i]) < 0.1) {
						IfOnEllipseresult[i] = 1;
					}
				}
			}
		}
		else {
			return fiterror();
		}
	}
	else {
		//如果丢失点数设置为小于0，开始执行其他拟合方式
		if (m_nFittingType == 2) {
			InsRectangleAffine ellipseresult;
			fittingEllipse(PointsInput, ellipseresult);
			ellipse = ellipseresult;
			if (abs(ellipse.RadiusL+1) < 1e-6 || abs(ellipse.RadiusS+1) < 1e-6) {
				return fiterror();
			}
			else {
				int nSize1 = PointsInput.size() - 1;
				if (nSize1 >= 0) {
					for (int i = 0; i < PointsInput.size(); i++) {
						double dist = abs(DistancePointEllipse2D(PointsInput[i].x, PointsInput[i].y, ellipse));
						IfOnEllipseresult[i] = true;
					}
				}
			}
		}
		else if (m_nFittingType == 3) {
			InsRectangleAffine ellipseresult;
			fittingEllipseAMS(PointsInput, ellipseresult);
			ellipse = ellipseresult;
			if (abs(ellipse.RadiusL + 1) < 1e-6 || abs(ellipse.RadiusS + 1) < 1e-6) {
				return fiterror();
			}
			else {
				int nSize1 = PointsInput.size() - 1;
				if (nSize1 >= 0) {
					for (int i = 0; i < PointsInput.size(); i++) {
						double dist = DistancePointEllipse2D(PointsInput[i].x, PointsInput[i].y, ellipse);
						IfOnEllipseresult[i] = true;
					}
				}
			}
		}
		else if (m_nFittingType == 4) {
			InsRectangleAffine ellipseresult;
			fittingEllipseDirect(PointsInput, ellipseresult);
			ellipse = ellipseresult;
			if (abs(ellipse.RadiusL + 1) < 1e-6 || abs(ellipse.RadiusS + 1) < 1e-6) {
				return fiterror();
			}
			else {
				int nSize1 = PointsInput.size() - 1;
				if (nSize1 >= 0) {
					for (int i = 0; i < PointsInput.size(); i++) {
						double dist = abs(DistancePointEllipse2D(PointsInput[i].x, PointsInput[i].y, ellipse));
						IfOnEllipseresult[i] = true;
					}
				}
			}
		}
		else {             // if (m_nFittingType == 5)
			InsRectangleAffine ellipseresult;
			fittingEllipseRansac(PointsInput, ellipseresult);
			ellipse = ellipseresult;
			if (abs(ellipse.RadiusL + 1) < 1e-6 || abs(ellipse.RadiusS + 1) < 1e-6) {
				return fiterror();
			}
			else {
				int nSize1 = PointsInput.size() - 1;
				if (nSize1 >= 0) {
					for (int i = 0; i < PointsInput.size(); i++) {
						double dist = abs(DistancePointEllipse2D(PointsInput[i].x, PointsInput[i].y, ellipse));
						if (dist < m_dthresholdFitting) {
							IfOnEllipseresult[i] = true;
						}
					}
				}
			}
		}
	}


	//计算哪些点参与拟合
	//【3】开始计算拟合误差
	ellipseresult.angle = normalizeAngle_halfPI(ellipseresult.angle);
	//
	if (abs(ellipse.RadiusL + 1) < 1e-6 || abs(ellipse.RadiusS + 1) < 1e-6) {
		return fiterror();
	}
	//【3】开始计算拟合误差
	Distances.clear();
	RMS = 0;
	for (int i = 0; i < PointsInput.size(); i++) {
		//if (IfOnEllipseresult[i] != 0) {
		//	Distances.push_back(abs(DistancePointEllipse2D(PointsInput[i].x, PointsInput[i].y, ellipseresult)));
		//}
		//else {
		//	Distances.push_back(-1);
		//}
		Distances.push_back(abs(DistancePointEllipse2D(PointsInput[i].x, PointsInput[i].y, ellipseresult)));
	}
	//
	double RMSPOW = 0;
	double RMSNum = 0;
	for (int i = 0; i < Distances.size(); i++) {
		if (Distances[i] > -0.5) {
			RMSNum++;
			RMSPOW += Distances[i] * Distances[i];  //
		}
	}
	RMS = sqrt(RMSPOW / RMSNum);
	return true;
}






//
//bool FittingEllipse::run(InsEllipse& ellipse) {
//	int nSize = PointsInput.size() - 1;
//	Point2d Center = Point2d(-1, -1);
//	double Radius1 = 0;
//	double Radius2 = 0;
//	double angle = 0;
//	//开始执行拟合
//	IfOnEllipseresult.clear();
//	for (int i = 0; i < PointsInput.size(); i++) {
//		IfOnEllipseresult.push_back(0);
//	}
//	//
//	if (this->m_nFittingType==0) {
//		//【1】丢失点数拟合
//		vector<cv::Point2f> pointsused;
//		this->MissingPointsEllipseFilter(PointsInput, ellipse, pointsused);
//		if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//			IfOnEllipseresult.clear();
//			Distances.clear();
//			for (int i = 0; i < PointsInput.size(); i++) {
//				IfOnEllipseresult.push_back(0);
//				Distances.push_back(-1);
//			}
//			return false;
//		}
//		else {
//			//
//			for (int i = 0; i < PointsInput.size(); i++) {
//				for (Point2f point : pointsused) {
//					if (insmathobject.distancepointpoint(point, PointsInput[i]) < 0.1) {
//						IfOnEllipseresult[i] = 1;
//					}
//				}
//			}
//		}
//	}
//	else if (this->m_nFittingType == 1) {
//		//【2】强制保留五点的丢失点数拟合
//		vector<cv::Point2f> pointsused;
//		this->MissingPointsEllipseFilter_ForceSave5Points(PointsInput, ellipse, pointsused);
//		if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//			IfOnEllipseresult.clear();
//			Distances.clear();
//			for (int i = 0; i < PointsInput.size(); i++) {
//				IfOnEllipseresult.push_back(0);
//				Distances.push_back(-1);
//			}
//			return false;
//		}
//		else {
//			//
//			for (int i = 0; i < PointsInput.size(); i++) {
//				for (Point2f point : pointsused) {
//					if (insmathobject.distancepointpoint(point, PointsInput[i]) < 0.1) {
//						IfOnEllipseresult[i] = 1;
//					}
//				}
//			}
//		}
//	}
//	else {
//		//如果丢失点数设置为小于0，开始执行其他拟合方式
//		if (m_nFittingType == 2) {
//			InsRectangleAffine ellipseresult;
//			fittingEllipse(PointsInput, ellipseresult);
//			ellipse = ellipseresult;
//			if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//				IfOnEllipseresult.clear();
//				Distances.clear();
//				for (int i = 0; i < PointsInput.size(); i++) {
//					IfOnEllipseresult.push_back(0);
//					Distances.push_back(-1);
//				}
//				return false;
//			}
//			else {
//				int nSize1 = PointsInput.size() - 1;
//				if (nSize1 >= 0) {
//					for (int i = 0; i < PointsInput.size(); i++) {
//						double ptemp;
//						double dist = insmathobject.DistancePointEllipse(PointsInput[i].x, PointsInput[i].y, ellipse, ptemp,ptemp);
//						if (dist < m_dthresholdFitting) {
//							IfOnEllipseresult[i] = true;
//						}
//					}
//				}
//			}
//		}
//		else if (m_nFittingType == 3) {
//			InsRectangleAffine ellipseresult;
//			fittingEllipseAMS(PointsInput, ellipseresult);
//			ellipse = ellipseresult;
//			if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//				IfOnEllipseresult.clear();
//				Distances.clear();
//				for (int i = 0; i < PointsInput.size(); i++) {
//					IfOnEllipseresult.push_back(0);
//					Distances.push_back(-1);
//				}
//				return false;
//			}
//			else {
//				int nSize1 = PointsInput.size() - 1;
//				if (nSize1 >= 0) {
//					
//					for (int i = 0; i < PointsInput.size(); i++) {
//						double ptemp;
//						double dist = insmathobject.DistancePointEllipse(PointsInput[i].x, PointsInput[i].y, ellipse, ptemp, ptemp);
//						if (dist < m_dthresholdFitting) {
//							IfOnEllipseresult[i] = true;
//						}
//					}
//				}
//			}
//		}
//		else if (m_nFittingType == 4) {
//			InsRectangleAffine ellipseresult;
//			fittingEllipseDirect(PointsInput, ellipseresult);
//			ellipse = ellipseresult;
//			if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//				IfOnEllipseresult.clear();
//				Distances.clear();
//				for (int i = 0; i < PointsInput.size(); i++) {
//					IfOnEllipseresult.push_back(0);
//					Distances.push_back(-1);
//				}
//				return false;
//			}
//			else {
//				int nSize1 = PointsInput.size() - 1;
//				if (nSize1 >= 0) {
//					for (int i = 0; i < PointsInput.size(); i++) {
//						double ptemp;
//						double dist = insmathobject.DistancePointEllipse(PointsInput[i].x, PointsInput[i].y, ellipse, ptemp, ptemp);
//						if (dist < m_dthresholdFitting) {
//							IfOnEllipseresult[i] = true;
//						}
//					}
//				}
//			}
//		}
//		else {             // if (m_nFittingType == 5)
//			InsRectangleAffine ellipseresult;
//			fittingEllipseRansac(PointsInput, ellipseresult);
//			ellipse = ellipseresult;
//			if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//				IfOnEllipseresult.clear();
//				Distances.clear();
//				for (int i = 0; i < PointsInput.size(); i++) {
//					IfOnEllipseresult.push_back(0);
//					Distances.push_back(-1);
//				}
//				return false;
//			}
//			else {
//				int nSize1 = PointsInput.size() - 1;
//				if (nSize1 >= 0) {
//					//EllipseRansacFilter(all_EdgePoints, WithinPoints);              //sigma,最大迭代次数
//					//判断哪些卡尺的点参与了拟合
//					//for (int i = 0; i < PointsInput.size(); i++) {
//					//	//判断当前点在不在all_EdgePoints内，如果在IfOnLineresult[i]赋1
//					//	for (Point2d point : all_EdgePoints) {
//					//		//if (distance_pp(point, PointsInput[i]) < 0.1) {
//					//		//	IfOnEllipseresult[i] = 1;
//					//		//}
//					//		if (DistancePointEllipseTool(point, ellipseresult) < m_dthresholdFitting) {
//					//			IfOnEllipseresult[i] = 1;
//					//		}
//					//	}
//					//}
//
//					for (int i = 0; i < PointsInput.size(); i++) {
//						double ptemp;
//						double dist = insmathobject.DistancePointEllipse(PointsInput[i].x, PointsInput[i].y, ellipse, ptemp, ptemp);
//						if (dist < m_dthresholdFitting) {
//							IfOnEllipseresult[i] = true;
//						}
//					}
//				}
//			}
//		}
//		//else {
//		//	vector<cv::Point2f> PointsWithin;
//		//	EllipseRansacFilter(PointsInput, PointsWithin);
//		//	RectangleAffinedIns ellipseresult;
//		//	fittingEllipse(PointsWithin, ellipseresult);
//		//	ellipse = ellipseresult;
//		//	if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
//		//		IfOnEllipseresult.clear();
//		//		Distances.clear();
//		//		for (int i = 0; i < PointsInput.size(); i++) {
//		//			IfOnEllipseresult.push_back(0);
//		//			Distances.push_back(-1);
//		//		}
//		//		return false;
//		//	}
//		//	else {
//		//		int nSize1 = PointsInput.size() - 1;
//		//		if (nSize1 >= 0) {
//		//			//EllipseRansacFilter(all_EdgePoints, WithinPoints);              //sigma,最大迭代次数
//		//			//判断哪些卡尺的点参与了拟合
//		//			//for (int i = 0; i < PointsInput.size(); i++) {
//		//			//	//判断当前点在不在all_EdgePoints内，如果在IfOnLineresult[i]赋1
//		//			//	for (Point2d point : all_EdgePoints) {
//		//			//		//if (distance_pp(point, PointsInput[i]) < 0.1) {
//		//			//		//	IfOnEllipseresult[i] = 1;
//		//			//		//}
//		//			//		if (DistancePointEllipseTool(point, ellipseresult) < m_dthresholdFitting) {
//		//			//			IfOnEllipseresult[i] = 1;
//		//			//		}
//		//			//	}
//		//			//}
//		//			for (int i = 0; i < PointsInput.size(); i++) {
//		//				//}
//		//				double dist = DistancePointEllipseTool(PointsInput[i], ellipse);
//		//				if (dist < m_dthresholdFitting) {
//		//					IfOnEllipseresult[i] = true;
//		//				}
//		//			}
//		//		}
//		//	}
//		//}
//	}
//
//
//	//计算哪些点参与拟合
//	//【3】开始计算拟合误差
//	if (abs(ellipseresult.Center.x) < 1e-6 && abs(ellipseresult.Center.y) < 1e-6) {
//		//
//		for (int i = 0; i < PointsInput.size(); i++) {
//			IfOnEllipseresult[i] = 0;
//			Distances.push_back(-1);
//		}
//		//
//		RMS = -1;
//		return false;
//	}
//	//【3】开始计算拟合误差
//	Distances.clear();
//	RMS = 0;
//	for (int i = 0; i < PointsInput.size(); i++) {
//		if (IfOnEllipseresult[i] != 0) {
//			double ptemp;
//			Distances.push_back(insmathobject.DistancePointEllipse(PointsInput[i].x, PointsInput[i].y, ellipseresult, ptemp, ptemp)); 
//		}
//		else {
//			Distances.push_back(-1);
//		}
//	}
//	//
//	double RMSPOW = 0;
//	double RMSNum = 0;
//	for (int i = 0; i < Distances.size(); i++) {
//		if (Distances[i] > -0.5) {
//			RMSNum++;
//			RMSPOW += Distances[i] * Distances[i];
//		}
//	}
//	RMS = sqrt(RMSPOW / RMSNum);
//	return true;
//}





	bool FittingEllipse::SetParameters(vector<cv::Point2f> points, ParamNamesFittingEllipse param)
	{
		m_dthresholdFitting = param.Threshold_FittingEllipse;
		m_nMaxiterations = param.Maxiterations_FittingEllipse;
		m_nMissingPoints = param.MissingPoints_FittingEllipse;
		m_nFittingType = param.FittingType_FittingEllipse;
		//
		PointsInput.clear();
		PointsInput.insert(PointsInput.end(), points.begin(), points.end());
		//
		return true;
	}
}





//【原版本】丢失点数：把每个点去掉，计算其他点到当前拟合椭圆的rms，找rms最小的椭圆，强制保留五个点拟合一个圆



//bool FittingEllipse::MissingPointsEllipseFilter_ForceSave5Points(const vector<Point2f>& points, InsEllipse& ellipse, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	ellipse.Center = cv::Point2d(-1, -1);
//	ellipse.RadiusL = -1;
//	ellipse.RadiusS = -1;
//	ellipse.angle = -1;
//	//
//	if (pointsnum >= 5) {
//		vector<vector<int>> missing_permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, min(this->m_nMissingPoints, pointsnum - 5), current, missing_permutations);
//		//
//		vector<double> rmss;
//		vector<InsEllipse> ellipses;
//		//计算所有可能取点组合的rms
//		for (int i = 0; i < missing_permutations.size(); i++) {
//			vector<Point2f> pointsfittingtemp = points;
//			//
//			std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), std::greater<int>());
//			for (int index : missing_permutations[i]) {
//				if (index >= 0 && index < pointsfittingtemp.size()) {
//					pointsfittingtemp.erase(pointsfittingtemp.begin() + index);
//				}
//			}
//			//
//			InsEllipse ellipsetemp;
//			if (LeastSquareEllipseFilter(pointsfittingtemp, ellipsetemp) == false) {
//				rmss.push_back(MaxDouble);
//				ellipses.push_back(ellipsetemp);
//				continue;
//			}
//			//
//			double rmstemp = 0;
//			for (int k = 0; k < pointsfittingtemp.size(); k++) {
//				rmstemp += abs(DistancePointEllipse2D(pointsfittingtemp[k].x, pointsfittingtemp[k].y, ellipsetemp));
//
//			}
//			rmss.push_back(rmstemp);
//			ellipses.push_back(ellipsetemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		ellipse = ellipses[index];
//		pointsused = points;
//		//
//		std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//		for (int index0 : missing_permutations[index]) {
//			if (index0 >= 0 && index0 < pointsused.size()) {
//				pointsused.erase(pointsused.begin() + index0);
//			}
//		}
//		return true;
//	}
//	return false;
//}



bool FittingEllipse::MissingPointsEllipseFilter_ForceSave5Points(const vector<cv::Point2f>& points, InsEllipse& ellipse, vector<cv::Point2f>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2f> pointsfitting = points;
	//
	this->m_nMissingPoints = min(pointsnum - 5, this->m_nMissingPoints);
	return this->MissingPointsEllipseFilter(points, ellipse, pointsused);
}



//【原版本】丢失点数：把每个点去掉，计算其他点到当前拟合椭圆的rms，找rms最小的椭圆

//bool FittingEllipse::MissingPointsEllipseFilter(const vector<Point2f>& points, InsEllipse& ellipse, vector<Point2f>& pointsused) {
//	int pointsnum = points.size();
//	vector<Point2f> pointsfitting = points;
//	//
//	pointsused.clear();
//	//
//	ellipse.Center = cv::Point2d(-1, -1);
//	ellipse.RadiusL = -1;
//	ellipse.RadiusS = -1;
//	ellipse.angle = -1;
//	//
//	if (pointsnum - this->m_nMissingPoints >= 5) {
//		vector<vector<int>> missing_permutations;
//		//
//		std::vector<int> current;
//		generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations);
//
//
//		//
//		vector<double> rmss;
//		vector<InsEllipse> ellipses;
//		//计算所有可能取点组合的rms
//		int missing_permutations_size = missing_permutations.size();
//		for (int i = 0; i < missing_permutations_size; i++) {
//
//			vector<Point2f> pointsfittingtemp = points;
//			//
//			std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), std::greater<int>());
//			for (int index : missing_permutations[i]) {
//				if (index >= 0 && index < pointsfittingtemp.size()) {
//					pointsfittingtemp.erase(pointsfittingtemp.begin() + index);
//				}
//			}
//			//
//			InsEllipse ellipsetemp;
//			if (LeastSquareEllipseFilter(pointsfittingtemp, ellipsetemp) == false) {
//				rmss.push_back(MaxDouble);
//				ellipses.push_back(ellipsetemp);
//				continue;
//			}
//
//
//
//			//
//			double rmstemp = 0;
//			if (missing_permutations_size >1) {
//				for (int k = 0; k < pointsfittingtemp.size(); k++) {
//					rmstemp += abs(DistancePointEllipse2D(pointsfittingtemp[k].x, pointsfittingtemp[k].y, ellipsetemp));
//
//				}
//			}
//
//			//
//			rmss.push_back(rmstemp);
//			ellipses.push_back(ellipsetemp);
//		}
//		//取rms最小的组合
//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
//		ellipse = ellipses[index];
//		pointsused = points;
//		//
//		std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
//		for (int index0 : missing_permutations[index]) {
//			if (index0 >= 0 && index0 < pointsused.size()) {
//				pointsused.erase(pointsused.begin() + index0);
//			}
//		}
//		return true;
//	}
//	return false;
//}






void FittingEllipse::fitEllipse2D_wods_except(const std::vector<cv::Point2f>& points, vector<vector<int>> missing_permutations, vector<InsEllipse>& ellipseresults, vector<float>& rmss)
{
	int count_missing_permutations = missing_permutations.size();

	ellipseresults.resize(count_missing_permutations);
	rmss.resize(count_missing_permutations);

	if (count_missing_permutations == 0) {
		return;
	}

	int count = points.size();
	int i, j;


	for (i = 0; i < count_missing_permutations;i++) {
		vector<cv::Point2f> pointsfittingtemp = points;
		//
		std::sort(missing_permutations[i].begin(), missing_permutations[i].end(), std::greater<int>());
		for (int index : missing_permutations[i]) {
			if (index >= 0 && index < pointsfittingtemp.size()) {
				pointsfittingtemp.erase(pointsfittingtemp.begin() + index);
			}
		}
		//
		InsEllipse ellipsetemp;
		if (LeastSquareEllipseFilter(pointsfittingtemp, ellipsetemp) == false) {
			rmss[i] = MaxDouble;
			ellipseresults[i] = ellipsetemp;
			continue;
		}
		//
		double rmstemp = 0;
		for (int k = 0; k < pointsfittingtemp.size(); k++) {
			rmstemp += abs(DistancePointEllipse2D(pointsfittingtemp[k].x, pointsfittingtemp[k].y, ellipsetemp));

		}
		rmss[i] = rmstemp;
		ellipseresults[i] = ellipsetemp;
	}


	return;
}






//【0321测试版本】
#include <numeric>
static vector<int> sort_indexes_as(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] < v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}



static vector<int> sort_indexes_ds(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] > v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}


void FittingEllipse::generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations) {
	// 如果当前组合数量已经达到最大限制，则直接返回
	if (combinations.size() >= maxCombinations) {
		return;
	}

	if (m == 0) {
		combinations.push_back(current);
		return;
	}

	for (int i = start; i < n; ++i) {
		current.push_back(i);
		// 递归生成组合
		generateCombinations_forces(n, m - 1, current, combinations, i + 1, maxCombinations);
		current.pop_back();

		// 检查是否已经达到最大组合数量，如果是，则直接返回
		if (combinations.size() >= maxCombinations) {
			return;
		}
	}
}

void FittingEllipse::generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start) {
	if (m == 0) {
		combinations.push_back(current);
		return;
	}

	for (int i = start; i < n; ++i) {
		current.push_back(i);
		generateCombinations(n, m - 1, current, combinations, i + 1);
		current.pop_back();
	}
}


bool FittingEllipse::MissingPointsEllipseFilter(const vector<cv::Point2f>& points, InsEllipse& ellipse, vector<cv::Point2f>& pointsused) {
	int pointsnum = points.size();
	vector<cv::Point2f> pointsfitting = points;
	//
	pointsused.clear();
	//
	ellipse.Center = cv::Point2d(-1, -1);
	ellipse.RadiusL = -1;
	ellipse.RadiusS = -1;
	ellipse.angle = -1;
	//
	if (pointsnum - this->m_nMissingPoints >= 5) {
		if (1) {                  //this->m_nMissingPoints < pointsnum / 2
			//【1】保留的点较多

			std::vector<int> current;
			vector<vector<int>> missing_permutations;
			bool flag;
			generateCombinations_forces(pointsnum, this->m_nMissingPoints, current, missing_permutations, 0, 2000);
			if (missing_permutations.size() >= 2000) {
				flag = false;
			}
			else {
				flag = true;
			}
			//
			if (flag == true || this->m_nMissingPoints<=3) {
				generateCombinations(pointsnum, this->m_nMissingPoints, current, missing_permutations,1);
				//
				vector<float> rmss;
				vector<InsEllipse> ellipses;
				//计算所有可能取点组合的rms
				this->fitEllipse2D_wods_except(points, missing_permutations, ellipses, rmss);
				//取rms最小的组合
				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
				ellipse = ellipses[index];
				pointsused = points;
				//
				std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
				for (int index0 : missing_permutations[index]) {
					if (index0 >= 0 && index0 < pointsused.size()) {
						pointsused.erase(pointsused.begin() + index0);
					}
				}
				return true;
			}
			else {
				//current.clear();
				//missing_permutations.clear();
				//generateCombinations_forces(pointsnum, 3, current, missing_permutations, 0, 2000);
				//if (missing_permutations.size() >= 2000) {
				//	flag = false;
				//}
				//else {
				//	flag = true;
				//}
				////
				if (1) {
					std::vector<int> current;
					vector<vector<int>> missing_permutations;
					//计算丢失四个点时的最优拟合结果
					generateCombinations(pointsnum, 3, current, missing_permutations,1);
					vector<float> rmss;
					vector<InsEllipse> ellipses;
					this->fitEllipse2D_wods_except(points, missing_permutations, ellipses, rmss);
					int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
					InsEllipse ellipse_temp = ellipses[index];
					vector<cv::Point2f> pointsused_temp = points;
					std::sort(missing_permutations[index].begin(), missing_permutations[index].end(), std::greater<int>());
					for (int index0 : missing_permutations[index]) {
						if (index0 >= 0 && index0 < pointsused_temp.size()) {
							pointsused_temp.erase(pointsused_temp.begin() + index0);
						}
					}
					//计算pointsused_temp到circle_temp的距离，对距离做从大到小排序
					std::vector<std::pair<int, float>> distances_temp;
					for (int index0 = 0; index0 < pointsused_temp.size(); index0++) {
						distances_temp.push_back(std::make_pair(index0, abs(DistancePointEllipse2D(pointsused_temp[index0].x, pointsused_temp[index0].y, ellipse_temp))));
					}
					std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
						return left.second > right.second;
					});
					//去除排序前this->m_nMissingPoints-3的点
					vector<int> eraseindexes;
					for (int index0 = 0; index0 < this->m_nMissingPoints - 3; index0++) {
						eraseindexes.push_back(distances_temp[index0].first);
					}
					std::sort(eraseindexes.begin(), eraseindexes.end(), std::greater<int>());
					for (int index0 : eraseindexes) {
						if (index0 >= 0 && index0 < pointsused_temp.size()) {
							pointsused_temp.erase(pointsused_temp.begin() + index0);
						}
					}
					//
					cv::Point2f center__;
					this->LeastSquareEllipseFilter(pointsused_temp, ellipse);
					pointsused = pointsused_temp;
					return true;
				}
			}
			return false;
		}
		//else {
		//	//【2】丢掉的点较多
		//	std::vector<int> current;
		//	vector<vector<int>> save_permutations;
		//	bool flag;
		//	//
		//	generateCombinations_forces(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations, 0, 10000);
		//	if (save_permutations.size() >= 10000) {
		//		flag = false;
		//	}
		//	else {
		//		flag = true;
		//	}
		//	//
		//	if (flag == true) {
		//		generateCombinations(pointsnum, pointsnum - this->m_nMissingPoints, current, save_permutations);
		//		//
		//		vector<float> rmss;
		//		vector<InsCircle> circles;
		//		//计算所有可能取点组合的rms
		//		this->fitCircle2D_wods_save(points, save_permutations, circles, rmss);
		//		//取rms最小的组合
		//		int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
		//		circle = circles[index];
		//		pointsused = {};
		//		//
		//		for (int index0 : save_permutations[index]) {
		//			pointsused.push_back(points[index0]);
		//		}
		//		return true;
		//	}
		//	else {
		//		if (pointsnum - this->m_nMissingPoints < 4) {
		//			//【特殊处理，先ransac再丢点】
		//			vector<Point2f> ExceptPoints;
		//			this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
		//			//
		//			vector<Point2f> pointsusedtemp;
		//			for (int i = 0; i < points.size(); i++) {
		//				int j = 0;
		//				for (; j < ExceptPoints.size(); j++) {
		//					if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
		//						break;
		//					}
		//				}
		//				if (j == ExceptPoints.size()) {
		//					pointsusedtemp.push_back(points[i]);
		//				}
		//			}
		//			//
		//			InsCircle circleresulttemp;
		//			this->LeastSquareCircleFilter(pointsusedtemp, circleresulttemp);
		//			//
		//			vector<double> distancesexcept;
		//			for (int a = 0; a < points.size(); a++) {
		//				distancesexcept.push_back(distancepointcircle_pow(points[a].x, points[a].y, circleresulttemp));
		//			}
		//			vector<int> indexesadd = sort_indexes_as(distancesexcept);
		//			for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
		//				pointsusedtemp.push_back(points[indexesadd[a]]);
		//			}
		//			pointsused = pointsusedtemp;
		//			this->LeastSquareCircleFilter(pointsused, circle);
		//			return true;
		//		}
		//		else {
		//			current.clear();
		//			save_permutations.clear();
		//			generateCombinations_forces(pointsnum, 3, current, save_permutations, 0, 10000);
		//			if (save_permutations.size() >= 10000) {
		//				flag = false;
		//			}
		//			else {
		//				flag = true;
		//			}
		//			//
		//			if (flag == true) {
		//				std::vector<int> current;
		//				vector<vector<int>> save_permutations;
		//				generateCombinations(pointsnum, 3, current, save_permutations);
		//				vector<float> rmss;
		//				vector<InsCircle> circles;
		//				this->fitCircle2D_wods_save(points, save_permutations, circles, rmss);
		//				int index = min_element(rmss.begin(), rmss.end()) - rmss.begin();
		//				InsCircle circle_temp = circles[index];
		//				vector<Point2f> pointsused_temp = {};
		//				for (int index0 : save_permutations[index]) {
		//					pointsused_temp.push_back(points[index0]);
		//				}
		//				//获取未选中的点集
		//				vector<Point2f> pointsnotused_temp = points;
		//				std::sort(save_permutations[index].begin(), save_permutations[index].end(), std::greater<int>());
		//				for (int index0 : save_permutations[index]) {
		//					if (index0 >= 0 && index0 < pointsnotused_temp.size()) {
		//						pointsnotused_temp.erase(pointsnotused_temp.begin() + index0);
		//					}
		//				}
		//				//[2]逐个加点，每次加入距离line_temp最近的点再继续迭代
		//				for (int i = 0; i < pointsnum - this->m_nMissingPoints - 4; i++) {
		//					//计算pointsnotused_temp到line_temp的距离，对距离做从小到大排序
		//					std::vector<std::pair<int, float>> distances_temp;
		//					for (int index0 = 0; index0 < pointsnotused_temp.size(); index0++) {
		//						distances_temp.push_back(std::make_pair(index0, distancepointcircle_pow(pointsnotused_temp[index0].x, pointsnotused_temp[index0].y, circle_temp)));
		//					}
		//					std::sort(distances_temp.begin(), distances_temp.end(), [](const auto& left, const auto& right) {
		//						return left.second < right.second;
		//					});
		//					//pointsnotused_temp去除排序第一的点,pointsused_temp添加该点
		//					pointsused_temp.push_back(pointsnotused_temp[distances_temp[0].first]);
		//					pointsnotused_temp.erase(pointsnotused_temp.begin() + distances_temp[0].first);
		//					this->LeastSquareCircleFilter(pointsused_temp, circle_temp);
		//				}
		//				//
		//				this->LeastSquareCircleFilter(pointsused_temp, circle);
		//				pointsused = pointsused_temp;
		//				return true;
		//			}
		//			else {
		//				//【特殊处理】
		//				vector<Point2f> ExceptPoints;
		//				this->RansacCircleFiler(points, ExceptPoints, 0.3, 1000);
		//				//
		//				vector<Point2f> pointsusedtemp;
		//				for (int i = 0; i < points.size(); i++) {
		//					int j = 0;
		//					for (; j < ExceptPoints.size(); j++) {
		//						if (insmathobject.distancepointpoint(ExceptPoints[j], points[i]) < 1e-6) {
		//							break;
		//						}
		//					}
		//					if (j == ExceptPoints.size()) {
		//						pointsusedtemp.push_back(points[i]);
		//					}
		//				}
		//				//
		//				InsCircle circleresulttemp;
		//				this->LeastSquareCircleFilter(pointsusedtemp, circleresulttemp);
		//				//
		//				vector<double> distancesexcept;
		//				for (int a = 0; a < points.size(); a++) {
		//					distancesexcept.push_back(distancepointcircle_pow(points[a].x, points[a].y, circleresulttemp));
		//				}
		//				vector<int> indexesadd = sort_indexes_as(distancesexcept);
		//				for (int a = 0; a < points.size() - m_nMissingPoints; a++) {
		//					pointsusedtemp.push_back(points[indexesadd[a]]);
		//				}
		//				pointsused = pointsusedtemp;
		//				this->LeastSquareCircleFilter(pointsused, circle);
		//				return true;
		//			}
		//		}
		//	}
		//	return false;
		//}
	}
	return false;

}












static inline cv::Point2d getOfs(int i, float eps)
{
	return cv::Point2d(((i & 1) * 2 - 1)*eps, ((i & 2) - 1)*eps);
}
#define CV_SWAP(a,b,t) ((t) = (a), (a) = (b), (b) = (t))



static cv::RotatedRect fitEllipseNoDirect(const vector<cv::Point2d>& _points)
{
	int i;
	int  n = _points.size();

	cv::RotatedRect box;

	if (n < 5) {
		return cv::RotatedRect(cv::Point2d(-1, -1), cv::Size2d(-1, -1), -1);
	}

	// New fitellipse algorithm, contributed by Dr. Daniel Weiss
	cv::Point2d c(0, 0);
	double gfp[5] = { 0 }, rp[5] = { 0 }, t, vd[25] = { 0 }, wd[5] = { 0 };
	const double min_eps = 1e-8;

	cv::AutoBuffer<double> _Ad(n * 12 + n);
	double *Ad = _Ad.data(), *ud = Ad + n * 5, *bd = ud + n * 5;
	cv::Point2d* ptsf_copy = (cv::Point2d*)(bd + n);

	// first fit for parameters A - E
	cv::Mat A(n, 5, CV_64F, Ad);
	cv::Mat b(n, 1, CV_64F, bd);
	cv::Mat x(5, 1, CV_64F, gfp);
	cv::Mat u(n, 1, CV_64F, ud);
	cv::Mat vt(5, 5, CV_64F, vd);
	cv::Mat w(5, 1, CV_64F, wd);

	{
		for (i = 0; i < n; i++)
		{
			cv::Point2d p = _points[i];
			ptsf_copy[i] = p;
			c += p;
		}
	}
	c.x /= n;
	c.y /= n;

	double s = 0;
	for (i = 0; i < n; i++)
	{
		cv::Point2d p = ptsf_copy[i];
		p -= c;
		s += fabs(p.x) + fabs(p.y);
	}
	double scale = 100. / (s > FLT_EPSILON ? s : FLT_EPSILON);

	for (i = 0; i < n; i++)
	{
		cv::Point2d p = ptsf_copy[i];
		p -= c;
		double px = p.x*scale;
		double py = p.y*scale;

		bd[i] = 10000.0; // 1.0?
		Ad[i * 5] = -px * px; // A - C signs inverted as proposed by APP
		Ad[i * 5 + 1] = -py * py;
		Ad[i * 5 + 2] = -px * py;
		Ad[i * 5 + 3] = px;
		Ad[i * 5 + 4] = py;
	}

	SVDecomp(A, w, u, vt);
	if (wd[0] * FLT_EPSILON > wd[4]) {
		float eps = (float)(s / (n * 2)*1e-3);
		for (i = 0; i < n; i++)
		{
			cv::Point2f p = ptsf_copy[i] + getOfs(i, eps);
			ptsf_copy[i] = p;
		}

		for (i = 0; i < n; i++)
		{
			cv::Point2d p = ptsf_copy[i];
			p -= c;
			double px = p.x*scale;
			double py = p.y*scale;
			bd[i] = 10000.0; // 1.0?
			Ad[i * 5] = -px * px; // A - C signs inverted as proposed by APP
			Ad[i * 5 + 1] = -py * py;
			Ad[i * 5 + 2] = -px * py;
			Ad[i * 5 + 3] = px;
			Ad[i * 5 + 4] = py;
		}
		SVDecomp(A, w, u, vt);
	}
	SVBackSubst(w, u, vt, b, x);

	// now use general-form parameters A - E to find the ellipse center:
	// differentiate general form wrt x/y to get two equations for cx and cy
	A = cv::Mat(2, 2, CV_64F, Ad);
	b = cv::Mat(2, 1, CV_64F, bd);
	x = cv::Mat(2, 1, CV_64F, rp);
	Ad[0] = 2 * gfp[0];
	Ad[1] = Ad[2] = gfp[2];
	Ad[3] = 2 * gfp[1];
	bd[0] = gfp[3];
	bd[1] = gfp[4];
	solve(A, b, x, cv::DECOMP_SVD);

	// re-fit for parameters A - C with those center coordinates
	A = cv::Mat(n, 3, CV_64F, Ad);
	b = cv::Mat(n, 1, CV_64F, bd);
	x = cv::Mat(3, 1, CV_64F, gfp);
	for (i = 0; i < n; i++)
	{
		cv::Point2d p = ptsf_copy[i];
		p -= c;
		double px = p.x*scale;
		double py = p.y*scale;
		bd[i] = 1.0;
		Ad[i * 3] = (px - rp[0]) * (px - rp[0]);
		Ad[i * 3 + 1] = (py - rp[1]) * (py - rp[1]);
		Ad[i * 3 + 2] = (px - rp[0]) * (py - rp[1]);
	}
	solve(A, b, x, cv::DECOMP_SVD);

	// store angle and radii
	rp[4] = -0.5 * atan2(gfp[2], gfp[1] - gfp[0]); // convert from APP angle usage
	if (fabs(gfp[2]) > min_eps)
		t = gfp[2] / sin(-2.0 * rp[4]);
	else // ellipse is rotated by an integer multiple of pi/2
		t = gfp[1] - gfp[0];
	rp[2] = fabs(gfp[0] + gfp[1] - t);
	if (rp[2] > min_eps)
		rp[2] = std::sqrt(2.0 / rp[2]);
	rp[3] = fabs(gfp[0] + gfp[1] + t);
	if (rp[3] > min_eps)
		rp[3] = std::sqrt(2.0 / rp[3]);

	box.center.x = (float)(rp[0] / scale) + c.x;
	box.center.y = (float)(rp[1] / scale) + c.y;
	box.size.width = (float)(rp[2] * 2 / scale);
	box.size.height = (float)(rp[3] * 2 / scale);
	if (box.size.width > box.size.height)
	{
		float tmp;
		CV_SWAP(box.size.width, box.size.height, tmp);
		box.angle = (float)(90 + rp[4] * 180 / CV_PI);
	}
	if (box.angle < -180)
		box.angle += 360;
	if (box.angle > 360)
		box.angle -= 360;

	return box;
}




//cv::RotatedRect fitEllipseDirect2D(const vector<Point2f>& _points)
//{
//	int i;
//	int n = _points.size();
//	float eps = 0;
//	Point2f p;
//
//	RotatedRect box;
//
//	if (n < 5) {
//		return cv::RotatedRect(Point2f(-1, -1), Size2f(-1, -1), -1);
//	}
//
//
//	
//
//	Mat A(n, 6, CV_64F);
//	Matx<double, 6, 6> DM;
//	Matx33d M, TM, Q;
//	Matx<double, 3, 1> pVec;
//	double x0, y0, a, b, theta, Ts;
//	double DM05, DM15, DM25, DM35, DM45, DM55, DM44, DM04, DM34, DM54, DM53, DM03, DM33, DM23, DM13, DM14, DM24, DM43;
//	double DM35_DM44, DM34_DM45, DM35_DM54, DM45_DM54, DM34_DM55, DM44_DM55, DM33_DM45, DM35_DM43, DM35_DM53;
//	double DM45_DM53, DM33_DM55, DM43_DM55, DM44_DM53, DM33_DM54, DM34_DM53, DM43_DM54, DM34_DM43, DM33_DM44;
//	//
//	double DM35_DM44_DM34_DM45, DM34_DM55_DM35_DM54, DM45_DM54_DM44_DM55, DM33_DM45_DM35_DM43, DM35_DM53_DM33_DM55;
//	double DM43_DM55_DM45_DM53, DM34_DM43_DM33_DM44, DM33_DM54_DM34_DM53, DM44_DM53_DM43_DM54;
//
//
//	
//	Point2d c(0., 0.);
//	for (i = 0; i < n; i++)
//	{
//		p = _points[i];
//		c.x += p.x;
//		c.y += p.y;
//	}
//	c.x /= n;
//	c.y /= n;
//
//
//	double s = 0;
//	for (i = 0; i < n; i++)
//	{
//		p = _points[i];
//		s += fabs(p.x - c.x) + fabs(p.y - c.y);
//	}
//	double scale = 100. / (s > FLT_EPSILON ? s : (double)FLT_EPSILON);
//
//	// 
//	int iter = 0;
//	for (iter = 0; iter < 2; iter++) {
//		for (i = 0; i < n; i++)
//		{
//			 p = _points[i];
//			 //
//			Point2f delta(((i & 1) * 2 - 1)*eps, ((i & 2) - 1)*eps);
//			double px = (p.x + delta.x - c.x)*scale;
//			double py = (p.y + delta.y - c.y)*scale;
//			//
//			double* data_A = A.ptr<double>(i);
//			data_A[0] = px * px;
//			data_A[1] = px * py;
//			data_A[2] = py * py;
//			data_A[3] = px;
//			data_A[4] = py;
//			data_A[5] = 1.0;
//		}
//		//
//		cv::mulTransposed(A, DM, true, noArray(), 1.0, -1);
//		DM *= (1.0 / n);
//		//
//		DM05 = DM(0, 5);
//		DM15 = DM(1, 5);
//		DM25 = DM(2, 5);
//		DM35 = DM(3, 5);
//		DM45 = DM(4, 5);
//		DM55 = DM(5, 5);
//		DM44 = DM(4, 4);
//		DM04 = DM(0, 4);
//		DM34 = DM(3, 4);
//		DM54 = DM(5, 4);
//		DM53 = DM(5, 3);
//		DM03 = DM(0, 3);
//		DM33 = DM(3, 3);
//		DM23 = DM(2, 3);
//		DM13 = DM(1, 3);
//		DM14 = DM(1, 4);
//		DM24 = DM(2, 4);
//		DM43 = DM(4, 3);
//		//
//		DM35_DM44 = DM35 * DM44;
//		DM34_DM45 = DM34 * DM45;
//		DM35_DM54 = DM35 * DM54;
//		DM45_DM54 = DM45 * DM54;
//		DM34_DM55 = DM34 * DM55;
//		DM44_DM55 = DM44 * DM55;
//		DM33_DM45 = DM33 * DM45;
//		DM35_DM43 = DM35 * DM43;
//		DM35_DM53 = DM35 * DM53;
//		DM45_DM53 = DM45 * DM53;
//		DM33_DM55 = DM33 * DM55;
//		DM43_DM55 = DM43 * DM55;
//		DM44_DM53 = DM44 * DM53;
//		DM33_DM54 = DM33 * DM54;
//		DM34_DM53 = DM34 * DM53;
//		DM43_DM54 = DM43 * DM54;
//		DM34_DM43 = DM34 * DM43;
//		DM33_DM44 = DM33 * DM44;
//		//
//		DM35_DM44_DM34_DM45 = DM35_DM44 - DM34_DM45;
//		DM34_DM55_DM35_DM54 = DM34_DM55 - DM35_DM54;
//		DM45_DM54_DM44_DM55 = DM45_DM54 - DM44_DM55;
//		DM33_DM45_DM35_DM43 = DM33_DM45 - DM35_DM43;
//		DM35_DM53_DM33_DM55 = DM35_DM53 - DM33_DM55;
//		DM43_DM55_DM45_DM53 = DM43_DM55 - DM45_DM53;
//		DM34_DM43_DM33_DM44 = DM34_DM43 - DM33_DM44;
//		DM33_DM54_DM34_DM53 = DM33_DM54 - DM34_DM53;
//		DM44_DM53_DM43_DM54 = DM44_DM53 - DM43_DM54;
//		//
//		TM(0, 0) = DM05 * DM35_DM44_DM34_DM45 + DM04 * DM34_DM55_DM35_DM54 + DM03 * DM45_DM54_DM44_DM55;
//		TM(0, 1) = DM15 * DM35_DM44_DM34_DM45 + DM14 * DM34_DM55_DM35_DM54 + DM13 * DM45_DM54_DM44_DM55;
//		TM(0, 2) = DM25 * DM35_DM44_DM34_DM45 + DM24 * DM34_DM55_DM35_DM54 + DM23 * DM45_DM54_DM44_DM55;
//
//		TM(1, 0) = DM05 * DM33_DM45_DM35_DM43 + DM04 * DM35_DM53_DM33_DM55 + DM03 * DM43_DM55_DM45_DM53;
//		TM(1, 1) = DM15 * DM33_DM45_DM35_DM43 + DM14 * DM35_DM53_DM33_DM55 + DM13 * DM43_DM55_DM45_DM53;
//		TM(1, 2) = DM25 * DM33_DM45_DM35_DM43 + DM24 * DM35_DM53_DM33_DM55 + DM23 * DM43_DM55_DM45_DM53;
//
//
//		TM(2, 0) = DM05 * DM34_DM43_DM33_DM44 + DM04 * DM33_DM54_DM34_DM53 + DM03 * DM44_DM53_DM43_DM54;
//		TM(2, 1) = DM15 * DM34_DM43_DM33_DM44 + DM14 * DM33_DM54_DM34_DM53 + DM13 * DM44_DM53_DM43_DM54;
//		TM(2, 2) = DM25 * DM34_DM43_DM33_DM44 + DM24 * DM33_DM54_DM34_DM53 + DM23 * DM44_DM53_DM43_DM54;
//
//		Ts = (DM35 * (DM43_DM54 - DM44_DM53) + DM34 * (DM45_DM53 - DM43_DM55) + DM33 * (DM44_DM55 - DM45_DM54));
//
//		M(0, 0) = (DM(2, 0) + (DM23*TM(0, 0) + DM24 * TM(1, 0) + DM25 * TM(2, 0)) / Ts) / 2.;
//		M(0, 1) = (DM(2, 1) + (DM23*TM(0, 1) + DM24 * TM(1, 1) + DM25 * TM(2, 1)) / Ts) / 2.;
//		M(0, 2) = (DM(2, 2) + (DM23*TM(0, 2) + DM24 * TM(1, 2) + DM25 * TM(2, 2)) / Ts) / 2.;
//		M(1, 0) = -DM(1, 0) - (DM13*TM(0, 0) + DM14 * TM(1, 0) + DM15 * TM(2, 0)) / Ts;
//		M(1, 1) = -DM(1, 1) - (DM13*TM(0, 1) + DM14 * TM(1, 1) + DM15 * TM(2, 1)) / Ts;
//		M(1, 2) = -DM(1, 2) - (DM13*TM(0, 2) + DM14 * TM(1, 2) + DM15 * TM(2, 2)) / Ts;
//		M(2, 0) = (DM(0, 0) + (DM03*TM(0, 0) + DM04 * TM(1, 0) + DM05 * TM(2, 0)) / Ts) / 2.;
//		M(2, 1) = (DM(0, 1) + (DM03*TM(0, 1) + DM04 * TM(1, 1) + DM05 * TM(2, 1)) / Ts) / 2.;
//		M(2, 2) = (DM(0, 2) + (DM03*TM(0, 2) + DM04 * TM(1, 2) + DM05 * TM(2, 2)) / Ts) / 2.;
//
//		double det = fabs(cv::determinant(M));
//		if (fabs(det) > 1.0e-10)
//			break;
//		eps = (float)(s / (n * 2)*1e-2);
//	}
//
//	if (iter < 2) {
//		Mat eVal, eVec;
//		eigenNonSymmetric(M, eVal, eVec);
//
//		// Select the eigen vector {a,b,c} which satisfies 4ac-b^2 > 0
//		double cond[3];
//		cond[0] = (4.0 * eVec.at<double>(0, 0) * eVec.at<double>(0, 2) - eVec.at<double>(0, 1) * eVec.at<double>(0, 1));
//		cond[1] = (4.0 * eVec.at<double>(1, 0) * eVec.at<double>(1, 2) - eVec.at<double>(1, 1) * eVec.at<double>(1, 1));
//		cond[2] = (4.0 * eVec.at<double>(2, 0) * eVec.at<double>(2, 2) - eVec.at<double>(2, 1) * eVec.at<double>(2, 1));
//		if (cond[0] < cond[1]) {
//			i = (cond[1] < cond[2]) ? 2 : 1;
//		}
//		else {
//			i = (cond[0] < cond[2]) ? 2 : 0;
//		}
//		//
//		double eVeci0 = eVec.at<double>(i, 0);
//		double eVeci1 = eVec.at<double>(i, 1);
//		double eVeci2 = eVec.at<double>(i, 2);
//
//		double norm = std::sqrt(eVeci0*eVeci0 + eVeci1 * eVeci1 + eVeci2 * eVeci2);
//		if (((eVeci0 < 0.0 ? -1 : 1) * (eVeci1 < 0.0 ? -1 : 1) * (eVeci2 < 0.0 ? -1 : 1)) <= 0.0) {
//			norm = -1.0*norm;
//		}
//		pVec(0) = eVeci0 / norm; pVec(1) = eVeci1 / norm; pVec(2) = eVeci2 / norm;
//
//		//  Q = (TM . pVec)/Ts;
//		Q(0, 0) = (TM(0, 0)*pVec(0) + TM(0, 1)*pVec(1) + TM(0, 2)*pVec(2)) / Ts;
//		Q(0, 1) = (TM(1, 0)*pVec(0) + TM(1, 1)*pVec(1) + TM(1, 2)*pVec(2)) / Ts;
//		Q(0, 2) = (TM(2, 0)*pVec(0) + TM(2, 1)*pVec(1) + TM(2, 2)*pVec(2)) / Ts;
//
//		// We compute the ellipse properties in the shifted coordinates as doing so improves the numerical accuracy.
//
//		double u1 = pVec(2)*Q(0, 0)*Q(0, 0) - pVec(1)*Q(0, 0)*Q(0, 1) + pVec(0)*Q(0, 1)*Q(0, 1) + pVec(1)*pVec(1)*Q(0, 2);
//		double u2 = pVec(0)*pVec(2)*Q(0, 2);
//		double l1 = sqrt(pVec(1)*pVec(1) + (pVec(0) - pVec(2))*(pVec(0) - pVec(2)));
//		double l2 = pVec(0) + pVec(2);
//		double l3 = pVec(1)*pVec(1) - 4 * pVec(0)*pVec(2);
//		double p1 = 2 * pVec(2)*Q(0, 0) - pVec(1)*Q(0, 1);
//		double p2 = 2 * pVec(0)*Q(0, 1) - pVec(1)*Q(0, 0);
//
//		x0 = (p1 / l3 / scale) + c.x;
//		y0 = (p2 / l3 / scale) + c.y;
//		a = sqrt(2.)*sqrt((u1 - 4.0*u2) / ((l1 - l2)*l3)) / scale;
//		b = sqrt(2.)*sqrt(-1.0*((u1 - 4.0*u2) / ((l1 + l2)*l3))) / scale;
//		if (pVec(1) == 0) {
//			if (pVec(0) < pVec(2)) {
//				theta = 0;
//			}
//			else {
//				theta = CV_PI / 2.;
//			}
//		}
//		else {
//			theta = CV_PI / 2. + 0.5*std::atan2(pVec(1), (pVec(0) - pVec(2)));
//		}
//
//		box.center.x = (float)x0;
//		box.center.y = (float)y0;
//		box.size.width = (float)(2.0*a);
//		box.size.height = (float)(2.0*b);
//		if (box.size.width > box.size.height)
//		{
//			float tmp;
//			CV_SWAP(box.size.width, box.size.height, tmp);
//			box.angle = (float)(fmod((90 + theta * 180 / CV_PI), 180.0));
//		}
//		else {
//			box.angle = (float)(fmod(theta * 180 / CV_PI, 180.0));
//		};
//	}
//	else {
//		box = fitEllipseNoDirect(_points);
//	}
//	return box;
//}


cv::Matx33d eigenToMat(const Eigen::MatrixXd& matrix) {
	cv::Matx33d mat;
	for (int i = 0; i < matrix.rows(); ++i) {
		for (int j = 0; j < matrix.cols(); ++j) {
			mat(i, j) = matrix(i, j);
		}
	}
	return mat;
}



cv::RotatedRect fitEllipseDirect2D(const vector<cv::Point2d>& _points)
{
	int i;
	int n = _points.size();
	float eps = 0;
	cv::Point2d p;

	cv::RotatedRect box;

	if (n < 5) {
		return cv::RotatedRect(cv::Point2d(-1, -1), cv::Size2d(-1, -1), -1);
	}


	//Mat A(n, 6, CV_64F);
	//Matx<double, 6, 6> DM;
	//Matx33d M, TM, Q;
	//Matx<double, 3, 1> pVec;


	MatrixXd A(n, 6);
	Matrix<double, 6, 6> DM;
	Matrix3d M, TM, Q;
	Matrix<double, 3, 1> pVec;

	double x0, y0, a, b, theta, Ts;
	double DM05, DM15, DM25, DM35, DM45, DM55, DM44, DM04, DM34, DM54, DM53, DM03, DM33, DM23, DM13, DM14, DM24, DM43;
	double DM35_DM44, DM34_DM45, DM35_DM54, DM45_DM54, DM34_DM55, DM44_DM55, DM33_DM45, DM35_DM43, DM35_DM53;
	double DM45_DM53, DM33_DM55, DM43_DM55, DM44_DM53, DM33_DM54, DM34_DM53, DM43_DM54, DM34_DM43, DM33_DM44;
	//
	double DM35_DM44_DM34_DM45, DM34_DM55_DM35_DM54, DM45_DM54_DM44_DM55, DM33_DM45_DM35_DM43, DM35_DM53_DM33_DM55;
	double DM43_DM55_DM45_DM53, DM34_DM43_DM33_DM44, DM33_DM54_DM34_DM53, DM44_DM53_DM43_DM54;



	cv::Point2d c(0., 0.);
	for (i = 0; i < n; i++)
	{
		p = _points[i];
		c.x += p.x;
		c.y += p.y;
	}
	c.x /= n;
	c.y /= n;


	double s = 0;
	for (i = 0; i < n; i++)
	{
		p = _points[i];
		s += fabs(p.x - c.x) + fabs(p.y - c.y);
	}
	double scale = 100. / (s > FLT_EPSILON ? s : (double)FLT_EPSILON);




	// 
	int iter = 0;
	for (iter = 0; iter < 2; iter++) {
		for (i = 0; i < n; i++)
		{
			p = _points[i];
			//
			cv::Point2d delta(((i & 1) * 2 - 1)*eps, ((i & 2) - 1)*eps);
			double px = (p.x + delta.x - c.x)*scale;
			double py = (p.y + delta.y - c.y)*scale;
			//
			A(i, 0) = px * px;
			A(i, 1) = px * py;
			A(i, 2) = py * py;
			A(i, 3) = px;
			A(i, 4) = py;
			A(i, 5) = 1.0;
		}
		//
		//cv::mulTransposed(A, DM, true, noArray(), 1.0, -1);
		//DM *= (1.0 / n);


		DM = A.transpose() *A / n;
		DM *= (1.0 / n);
		
		//
		DM05 = DM(0, 5);
		DM15 = DM(1, 5);
		DM25 = DM(2, 5);
		DM35 = DM(3, 5);
		DM45 = DM(4, 5);
		DM55 = DM(5, 5);
		DM44 = DM(4, 4);
		DM04 = DM(0, 4);
		DM34 = DM(3, 4);
		DM54 = DM(5, 4);
		DM53 = DM(5, 3);
		DM03 = DM(0, 3);
		DM33 = DM(3, 3);
		DM23 = DM(2, 3);
		DM13 = DM(1, 3);
		DM14 = DM(1, 4);
		DM24 = DM(2, 4);
		DM43 = DM(4, 3);
		//
		DM35_DM44 = DM35 * DM44;
		DM34_DM45 = DM34 * DM45;
		DM35_DM54 = DM35 * DM54;
		DM45_DM54 = DM45 * DM54;
		DM34_DM55 = DM34 * DM55;
		DM44_DM55 = DM44 * DM55;
		DM33_DM45 = DM33 * DM45;
		DM35_DM43 = DM35 * DM43;
		DM35_DM53 = DM35 * DM53;
		DM45_DM53 = DM45 * DM53;
		DM33_DM55 = DM33 * DM55;
		DM43_DM55 = DM43 * DM55;
		DM44_DM53 = DM44 * DM53;
		DM33_DM54 = DM33 * DM54;
		DM34_DM53 = DM34 * DM53;
		DM43_DM54 = DM43 * DM54;
		DM34_DM43 = DM34 * DM43;
		DM33_DM44 = DM33 * DM44;
		//
		DM35_DM44_DM34_DM45 = DM35_DM44 - DM34_DM45;
		DM34_DM55_DM35_DM54 = DM34_DM55 - DM35_DM54;
		DM45_DM54_DM44_DM55 = DM45_DM54 - DM44_DM55;
		DM33_DM45_DM35_DM43 = DM33_DM45 - DM35_DM43;
		DM35_DM53_DM33_DM55 = DM35_DM53 - DM33_DM55;
		DM43_DM55_DM45_DM53 = DM43_DM55 - DM45_DM53;
		DM34_DM43_DM33_DM44 = DM34_DM43 - DM33_DM44;
		DM33_DM54_DM34_DM53 = DM33_DM54 - DM34_DM53;
		DM44_DM53_DM43_DM54 = DM44_DM53 - DM43_DM54;
		//
		TM(0, 0) = DM05 * DM35_DM44_DM34_DM45 + DM04 * DM34_DM55_DM35_DM54 + DM03 * DM45_DM54_DM44_DM55;
		TM(0, 1) = DM15 * DM35_DM44_DM34_DM45 + DM14 * DM34_DM55_DM35_DM54 + DM13 * DM45_DM54_DM44_DM55;
		TM(0, 2) = DM25 * DM35_DM44_DM34_DM45 + DM24 * DM34_DM55_DM35_DM54 + DM23 * DM45_DM54_DM44_DM55;

		TM(1, 0) = DM05 * DM33_DM45_DM35_DM43 + DM04 * DM35_DM53_DM33_DM55 + DM03 * DM43_DM55_DM45_DM53;
		TM(1, 1) = DM15 * DM33_DM45_DM35_DM43 + DM14 * DM35_DM53_DM33_DM55 + DM13 * DM43_DM55_DM45_DM53;
		TM(1, 2) = DM25 * DM33_DM45_DM35_DM43 + DM24 * DM35_DM53_DM33_DM55 + DM23 * DM43_DM55_DM45_DM53;


		TM(2, 0) = DM05 * DM34_DM43_DM33_DM44 + DM04 * DM33_DM54_DM34_DM53 + DM03 * DM44_DM53_DM43_DM54;
		TM(2, 1) = DM15 * DM34_DM43_DM33_DM44 + DM14 * DM33_DM54_DM34_DM53 + DM13 * DM44_DM53_DM43_DM54;
		TM(2, 2) = DM25 * DM34_DM43_DM33_DM44 + DM24 * DM33_DM54_DM34_DM53 + DM23 * DM44_DM53_DM43_DM54;

		Ts = (DM35 * (DM43_DM54 - DM44_DM53) + DM34 * (DM45_DM53 - DM43_DM55) + DM33 * (DM44_DM55 - DM45_DM54));

		M(0, 0) = (DM(2, 0) + (DM23*TM(0, 0) + DM24 * TM(1, 0) + DM25 * TM(2, 0)) / Ts) / 2.;
		M(0, 1) = (DM(2, 1) + (DM23*TM(0, 1) + DM24 * TM(1, 1) + DM25 * TM(2, 1)) / Ts) / 2.;
		M(0, 2) = (DM(2, 2) + (DM23*TM(0, 2) + DM24 * TM(1, 2) + DM25 * TM(2, 2)) / Ts) / 2.;
		M(1, 0) = -DM(1, 0) - (DM13*TM(0, 0) + DM14 * TM(1, 0) + DM15 * TM(2, 0)) / Ts;
		M(1, 1) = -DM(1, 1) - (DM13*TM(0, 1) + DM14 * TM(1, 1) + DM15 * TM(2, 1)) / Ts;
		M(1, 2) = -DM(1, 2) - (DM13*TM(0, 2) + DM14 * TM(1, 2) + DM15 * TM(2, 2)) / Ts;
		M(2, 0) = (DM(0, 0) + (DM03*TM(0, 0) + DM04 * TM(1, 0) + DM05 * TM(2, 0)) / Ts) / 2.;
		M(2, 1) = (DM(0, 1) + (DM03*TM(0, 1) + DM04 * TM(1, 1) + DM05 * TM(2, 1)) / Ts) / 2.;
		M(2, 2) = (DM(0, 2) + (DM03*TM(0, 2) + DM04 * TM(1, 2) + DM05 * TM(2, 2)) / Ts) / 2.;
		//
		double det = fabs(M.determinant());
		if (fabs(det) > 1.0e-10) {
			break;
		}
		//
		eps = (float)(s / (n * 2)*1e-2);
	}







	if (iter < 2) {

		cv::Matx33d M_mat = eigenToMat(M);
		cv::Mat eVal, eVec;
		eigenNonSymmetric(M_mat, eVal, eVec);


		//Eigen::EigenSolver<Eigen::MatrixXd> solver(M);
		//Eigen::MatrixXd eVec = solver.eigenvectors().real();


		// Select the eigen vector {a,b,c} which satisfies 4ac-b^2 > 0
		double cond[3];
		cond[0] = (4.0 * eVec.at<double>(0, 0) * eVec.at<double>(0, 2) - eVec.at<double>(0, 1) * eVec.at<double>(0, 1));
		cond[1] = (4.0 * eVec.at<double>(1, 0) * eVec.at<double>(1, 2) - eVec.at<double>(1, 1) * eVec.at<double>(1, 1));
		cond[2] = (4.0 * eVec.at<double>(2, 0) * eVec.at<double>(2, 2) - eVec.at<double>(2, 1) * eVec.at<double>(2, 1));
		//cond[0] = (4.0 * eVec(0, 0) * eVec(0, 2) - eVec(0, 1) * eVec(0, 1));
		//cond[1] = (4.0 * eVec(1, 0) * eVec(1, 2) - eVec(1, 1) * eVec(1, 1));
		//cond[2] = (4.0 * eVec(2, 0) * eVec(2, 2) - eVec(2, 1) * eVec(2, 1));
		if (cond[0] < cond[1]) {
			i = (cond[1] < cond[2]) ? 2 : 1;
		}
		else {
			i = (cond[0] < cond[2]) ? 2 : 0;
		}
		//
		double eVeci0 = eVec.at<double>(i, 0);
		double eVeci1 = eVec.at<double>(i, 1);
		double eVeci2 = eVec.at<double>(i, 2);
		//double eVeci0 = eVec(i, 0);
		//double eVeci1 = eVec(i, 1);
		//double eVeci2 = eVec(i, 2);

		double norm = std::sqrt(eVeci0*eVeci0 + eVeci1 * eVeci1 + eVeci2 * eVeci2);
		if (((eVeci0 < 0.0 ? -1 : 1) * (eVeci1 < 0.0 ? -1 : 1) * (eVeci2 < 0.0 ? -1 : 1)) <= 0.0) {
			norm = -1.0*norm;
		}
		pVec(0) = eVeci0 / norm; pVec(1) = eVeci1 / norm; pVec(2) = eVeci2 / norm;

		//  Q = (TM . pVec)/Ts;
		Q(0, 0) = (TM(0, 0)*pVec(0) + TM(0, 1)*pVec(1) + TM(0, 2)*pVec(2)) / Ts;
		Q(0, 1) = (TM(1, 0)*pVec(0) + TM(1, 1)*pVec(1) + TM(1, 2)*pVec(2)) / Ts;
		Q(0, 2) = (TM(2, 0)*pVec(0) + TM(2, 1)*pVec(1) + TM(2, 2)*pVec(2)) / Ts;

		// We compute the ellipse properties in the shifted coordinates as doing so improves the numerical accuracy.

		double u1 = pVec(2)*Q(0, 0)*Q(0, 0) - pVec(1)*Q(0, 0)*Q(0, 1) + pVec(0)*Q(0, 1)*Q(0, 1) + pVec(1)*pVec(1)*Q(0, 2);
		double u2 = pVec(0)*pVec(2)*Q(0, 2);
		double l1 = sqrt(pVec(1)*pVec(1) + (pVec(0) - pVec(2))*(pVec(0) - pVec(2)));
		double l2 = pVec(0) + pVec(2);
		double l3 = pVec(1)*pVec(1) - 4 * pVec(0)*pVec(2);
		double p1 = 2 * pVec(2)*Q(0, 0) - pVec(1)*Q(0, 1);
		double p2 = 2 * pVec(0)*Q(0, 1) - pVec(1)*Q(0, 0);

		x0 = (p1 / l3 / scale) + c.x;
		y0 = (p2 / l3 / scale) + c.y;
		a = sqrt(2.)*sqrt((u1 - 4.0*u2) / ((l1 - l2)*l3)) / scale;
		b = sqrt(2.)*sqrt(-1.0*((u1 - 4.0*u2) / ((l1 + l2)*l3))) / scale;
		if (pVec(1) == 0) {
			if (pVec(0) < pVec(2)) {
				theta = 0;
			}
			else {
				theta = CV_PI / 2.;
			}
		}
		else {
			theta = CV_PI / 2. + 0.5*std::atan2(pVec(1), (pVec(0) - pVec(2)));
		}

		box.center.x = (float)x0;
		box.center.y = (float)y0;
		box.size.width = (float)(2.0*a);
		box.size.height = (float)(2.0*b);
		if (box.size.width > box.size.height)
		{
			float tmp;
			CV_SWAP(box.size.width, box.size.height, tmp);
			box.angle = (float)(fmod((90 + theta * 180 / CV_PI), 180.0));
		}
		else {
			box.angle = (float)(fmod(theta * 180 / CV_PI, 180.0));
		};
	}
	else {
		box = fitEllipseNoDirect(_points);
	}



	return box;
}




bool FittingEllipse::LeastSquareEllipseFilter(const vector<cv::Point2f>& points, InsEllipse& ellipseresult) {
	vector<cv::Point2f> points__;
	for (int i = 0; i < points.size(); i++) {
		points__.push_back(cv::Point2f(points[i].x, points[i].y));
	}
	//
	cv::RotatedRect rect;
	try {
		//rect = fitEllipseDirect2D(points);
		rect = cv::fitEllipseDirect(points__);
	}
	catch (...) {
		ellipseresult = InsEllipse(-1, -1, -1, -1, 0);
		return false;
	}

	if (rect.size.width<0.000001 || rect.size.height<0.000001) {
		ellipseresult = InsEllipse(-1,-1,-1,-1,0);
		return false;
	}
	else {
		ellipseresult = InsEllipse(byCVRotatedRect(rect));
		return true;
	}
}