#include"pch.h"
#include"ransac_ellipse2d.h"

namespace sac
{

	vector<cv::RotatedRect> ransacModelEllipse2D::testEllipse2dMulti(vector<cv::Point> points, vector < vector<cv::Point2d>>& PointWithins)
	{

		//【0】
		cv::RotatedRect rect = cv::minAreaRect(points);


		//【1】
		vector<cv::RotatedRect> ellipses;


		//【2】
		std::vector<sac::Point2D> pCloud2D;
		for (int i = 0; i < points.size(); i++)
		{
			pCloud2D.push_back(sac::Point2D(points[i].x, points[i].y));
		}

		//【3】		
		sac::ransacModelEllipse2D ellipse2D;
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
			vector<cv::Point2d> withpoint;
			//[1]
			ellipse2D.setInputCloud(pCloud2D);
			ellipse2D.computeModel(withpoint);
			ellipse2D.getInliers(inliers);
			ellipse2D.getModelCoefficients(parameter);
			if (inliers.size() < pCloud2D.size()*0.9)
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
			ellipses.push_back(cv::RotatedRect(ellipseCenter, ellipseSize, ellipseAngle));
			//
			PointWithins.push_back(withpoint);
			ellipse2D.removeInliders(pCloud2D, inliers);

		}

		return ellipses;
	}


	vector<cv::RotatedRect> ransacModelEllipse2D::testEllipse2dMulti(vector<cv::Point> points)
	{

		//【0】
		cv::RotatedRect rect = cv::minAreaRect(points);


		//【1】
		vector<cv::RotatedRect> ellipses;


		//【2】
		std::vector<sac::Point2D> pCloud2D;
		for (int i = 0; i < points.size(); i++)
		{
			pCloud2D.push_back(sac::Point2D(points[i].x, points[i].y));
		}

		//【3】
		sac::ransacModelEllipse2D ellipse2D;
		std::vector<int> inliers;
		sac::ModelCoefficient parameter;
		ellipse2D.setDistanceThreshold(10);
		ellipse2D.setMaxIterations(2000);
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
			ellipses.push_back(cv::RotatedRect(ellipseCenter, ellipseSize, ellipseAngle));
			ellipse2D.removeInliders(pCloud2D, inliers);
		}

		return ellipses;
	}

	std::vector<cv::RotatedRect> ransacModelEllipse2D::testEllipse2dMulti(vector<cv::Point> points, double lAxis, double sAxis, double ratioThld) {

		//【1】
		vector<cv::RotatedRect> ellipses;


		//【2】
		std::vector<sac::Point2D> pCloud2D;
		for (int i = 0; i < points.size(); i++)
		{
			pCloud2D.push_back(sac::Point2D(points[i].x, points[i].y));
		}

		//【3】
		sac::ransacModelEllipse2D ellipse2D;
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
			cv::Point2f ellipseCenter;
			ellipseCenter.x = (float)parameter.modelParam[0];
			ellipseCenter.y = (float)parameter.modelParam[1];
			cv::Size2f ellipseSize;
			ellipseSize.width = (float)parameter.modelParam[2] * 2;
			ellipseSize.height = (float)parameter.modelParam[3] * 2;
			float ellipseAngle = (float)parameter.modelParam[4];


			//[3]
			ellipses.push_back(cv::RotatedRect(ellipseCenter, ellipseSize, ellipseAngle));
			ellipse2D.removeInliders(pCloud2D, inliers);
		}

		return ellipses;
	}



	ransacModelEllipse2D::ransacModelEllipse2D(const PointCloud &cloud, double threshold, int max_iterations) :RansacModel(cloud, threshold, max_iterations)
	{
		spLAxis = 0;
		spSAxis = 0;
		spAngle = 0;
		spRatio = 0.2;
		m_dAvgError = -1;
		m_nMaxiterations = max_iterations;
		m_dthresholdFitting = threshold;
	}

	ransacModelEllipse2D::ransacModelEllipse2D(const PointCloud &cloud, const std::vector<int> &indices, double threshold, int max_iterations) :RansacModel
	(cloud, indices, threshold, max_iterations) {
		spLAxis = 0;
		spSAxis = 0;
		spAngle = 0;
		spRatio = 0.2;
		m_dAvgError = -1;
		m_nMaxiterations = max_iterations;
		m_dthresholdFitting = threshold;
	}

	ransacModelEllipse2D::ransacModelEllipse2D() {
		m_dAvgError = -1;
		m_nMaxiterations = 1000;
		m_dthresholdFitting = 10;
	}


	ransacModelEllipse2D::~ransacModelEllipse2D() {};



	bool ransacModelEllipse2D::isGoodSample(const std::vector<int> &samples) const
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

	bool ransacModelEllipse2D::computeModelCoefficients(const std::vector<int> &samples, ModelCoefficient &model_coefficient)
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





	int ransacModelEllipse2D::countWithinDistance(const ModelCoefficient model_coefficients, const double threshold)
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

	int ransacModelEllipse2D::countWithinDistance(const ModelCoefficient model_coefficients, const double threshold, double& avgError)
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
	void ransacModelEllipse2D::selectWithinDistance(const ModelCoefficient model_coefficients,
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


	bool ransacModelEllipse2D::computeModel()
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
	bool ransacModelEllipse2D::computeModel(vector<cv::Point2d>& pointswithin)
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
	void ransacModelEllipse2D::selectWithinDistance(const ModelCoefficient model_coefficients,
		const double threshold, std::vector<int> &inliers, std::vector<cv::Point2d> &pointsWithin)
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






}
