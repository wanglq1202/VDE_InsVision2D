#ifndef RANSAC_ELLIPSE2D_H_
#define RANSAC_ELLIPSE2D_H_
#include<opencv2/opencv.hpp>
#include<opencv2/highgui.hpp>
#include "ransac2d.h"
#include <vector>
using namespace std;

namespace sac
{
	class ransacModelEllipse2D : public RansacModel
	{
	public:
		using RansacModel::input_;
		using RansacModel::indices_;
		using RansacModel::error_sqr_dists_;
		typedef RansacModel::PointCloud PointCloud;
	public:
		ransacModelEllipse2D(const PointCloud &cloud, double threshold, int max_iterations);

		ransacModelEllipse2D(const PointCloud &cloud, const std::vector<int> &indices, double threshold, int max_iterations);

		ransacModelEllipse2D();

		~ransacModelEllipse2D();

	public:
		bool isGoodSample(const std::vector<int> &samples) const;
		bool computeModelCoefficients(const std::vector<int> &samples, ModelCoefficient &model_coefficient);
		bool computeModel(vector<cv::Point2d>& pointswithin);
		int countWithinDistance(const ModelCoefficient model_coefficients, const double threshold);
		int countWithinDistance(const ModelCoefficient model_coefficients, const double threshold, double& avgError);
		void selectWithinDistance(const ModelCoefficient model_coefficients, const double threshold, std::vector<int> &inliers);
		bool computeModel();
		vector<cv::RotatedRect> testEllipse2dMulti(vector<cv::Point> points, vector < vector<cv::Point2d>>& PointWithins);
		vector<cv::RotatedRect>testEllipse2dMulti(vector<cv::Point> points);
		vector<cv::RotatedRect>testEllipse2dMulti(vector<cv::Point> points, double lAxis, double sAxis, double ratioThld);
		void selectWithinDistance(const ModelCoefficient model_coefficients,
			const double threshold, std::vector<int> &inliers, std::vector<cv::Point2d> &pointsWithin);
	public:

		modelType getModelType()const { return MODEL_ELLIPSE2D; }

		inline double getAvgError() { return m_dAvgError; }


		inline void setSpecficAxisLength(const double lAxis, const double sAxis, const double ratioThld)
		{
			spLAxis = lAxis;
			spSAxis = sAxis;
			spRatio = ratioThld;
			return;
		}

		
		inline void setSpecficAngle(const double angle)
		{
			spAngle = angle;
			return;
		}

	public:
		double  m_dthresholdFitting;
		int     m_nMaxiterations;

	private:
		double spLAxis;
		double spSAxis;
		double spAngle;
		double spRatio;
		double m_dAvgError;
	};
}


#endif
