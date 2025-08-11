#define RANSAC_ELLIPSE2D_H_
#include<opencv2/opencv.hpp>
#include<opencv2/highgui.hpp>
#include "ransac2d.h"
#include <vector>
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
using namespace std;
using namespace sac;



namespace sac
{

	struct ParamNamesFittingEllipse {
		double Threshold_FittingEllipse;
		int Maxiterations_FittingEllipse;
		int MissingPoints_FittingEllipse;
		int FittingType_FittingEllipse;
	};



	class FittingEllipse : public RansacModel , public InsVision2DBase
	{
	public:
		using RansacModel::input_;
		using RansacModel::indices_;
		using RansacModel::error_sqr_dists_;
		typedef RansacModel::PointCloud PointCloud;
	public:
		bool run();
		bool run(InsEllipse& ellipse);
		bool SetParameters(vector<cv::Point2f> points, ParamNamesFittingEllipse param);
		//
		bool fiterror();
	private:
		void fittingEllipse(vector<cv::Point2f>pdPoints, InsRectangleAffine& rectEllipse);
		void fittingEllipseAMS(vector<cv::Point2f>pdPoints, InsRectangleAffine& rectEllipse);
		void fittingEllipseDirect(vector<cv::Point2f>& pdPoints, InsRectangleAffine& rectEllipse);
		void fittingEllipseRansac(vector<cv::Point2f>pdPoints, InsRectangleAffine& rectEllipse);
		void fitEllipse2D_wods_except(const std::vector<cv::Point2f>& points, vector<vector<int>> missing_permutations, vector<InsEllipse>& ellipseresults, vector<float>& rmss);


		void  generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations);
		void  generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start);
	private:
		//[20230609]VP：基于丢失点数的椭圆拟合算法
		//当丢失点数大于给进点数时，强制保留五个点拟合一个圆
		bool MissingPointsEllipseFilter_ForceSave5Points(const vector<cv::Point2f>& points, InsEllipse& ellipse, vector<cv::Point2f>& pointsused);
		//和vp一样的拟合方式
		bool MissingPointsEllipseFilter(const vector<cv::Point2f>& points, InsEllipse& ellipse, vector<cv::Point2f>& pointsused);
		//
		bool LeastSquareEllipseFilter(const vector<cv::Point2f>& points, InsEllipse& ellipseresult);
	public:
		FittingEllipse(const PointCloud &cloud, double threshold, int max_iterations);

		FittingEllipse(const PointCloud &cloud, const std::vector<int> &indices, double threshold, int max_iterations);

		FittingEllipse();

		~FittingEllipse();

	public:
		bool isGoodSample(const std::vector<int> &samples) const;
		bool computeModelCoefficients(const std::vector<int> &samples, ModelCoefficient &model_coefficient);
		bool computeModel(vector<cv::Point2f>& pointswithin);
		int countWithinDistance(const ModelCoefficient model_coefficients, const double threshold);
		int countWithinDistance(const ModelCoefficient model_coefficients, const double threshold, double& avgError);
		void selectWithinDistance(const ModelCoefficient model_coefficients, const double threshold, std::vector<int> &inliers);
		bool computeModel();
		vector<InsRectangleAffine> testEllipse2dMulti(vector<cv::Point2f> points, vector < vector<cv::Point2f>>& PointWithins);
		vector<InsRectangleAffine>testEllipse2dMulti(vector<cv::Point2f> points);
		vector<InsRectangleAffine>testEllipse2dMulti(vector<cv::Point2f> points, double lAxis, double sAxis, double ratioThld);
		void selectWithinDistance(const ModelCoefficient model_coefficients,
			const double threshold, std::vector<int> &inliers, std::vector<cv::Point2f> &pointsWithin);
		void EllipseRansacFilter(vector<cv::Point2f>pdPoints, vector<cv::Point2f>& PointsWithin);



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
		double  m_dthresholdFitting = 5;
		int     m_nMaxiterations = 1000;
		int     m_nMissingPoints =0;
		int     m_nFittingType = 0;

	private:
		double spLAxis;
		double spSAxis;
		double spAngle;
		double spRatio;
		double m_dAvgError;
	public:
		vector<cv::Point2f> PointsInput;
	public:
		InsEllipse ellipseresult;
		//
		vector <bool>  IfOnEllipseresult;
		//拟合信息
		vector<double>   Distances;
		double RMS;
	};
}




//typedef struct _CFitEllipseResult_Ins
//{
//	ccInsEllipse ellipseresult;
//	//
//	ccInsPoint* points;
//	double* xs;
//	double* ys;
//	double* Distances;
//	int* used;
//	//
//	double RMS;
//	int numPoints;
//
//
//}CFitEllipseResult_Ins;



typedef struct _CFitEllipseResult_Ins
{
	ccInsEllipse ellipseresult;
	//
	double* Distances;
	int* used;
	//
	double RMS;


}CFitEllipseResult_Ins;