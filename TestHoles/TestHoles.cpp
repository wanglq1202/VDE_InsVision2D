//#include"BlobApis.h"
#include <ctime>
#include <vector>
#include<opencv2/opencv.hpp>
#include"FunctionBase.h"
#include"InsMath.h"
#include"InsDetectMEThole.h"
#include"ins_logger.h"
#pragma comment(lib,"./ins_logger.lib")
using namespace std;


int TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return 0;
	if ((Width <= 0) || (Height <= 0))							return 0;
	if (Channel != 1)											return 0;
	int Status = 1;

	if (Dest != Src)
		memcpy(Dest, Src, Height * Stride * sizeof(unsigned char));
	if ((Amount == 0) || (Amount == 1))		//	无需处理的
	{
		Status = 1;
	}
	else
	{
		int StartPos = 0, EndPos = 0;
		unsigned short *GrowQueueX = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned short *GrowQueueY = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned char *MagicFlag = (unsigned char *)calloc(Height * Stride, sizeof(unsigned char));
		if ((GrowQueueX == NULL) || (GrowQueueY == NULL) || (MagicFlag == NULL))
		{
			Status = 0;
			//
			if (GrowQueueX != NULL)	std::free(GrowQueueX);
			if (GrowQueueY != NULL)std::free(GrowQueueY);
			if (MagicFlag != NULL)	std::free(MagicFlag);
		}
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePS = Src + Y * Stride;
			unsigned char *LinePM = MagicFlag + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				//	是个特征点，而且这个点之前还没有被处理过
				if ((LinePS[X] == 255) && (LinePM[X] == 0))
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					//	标记这个点被处理过了
					LinePM[X] = 1;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];			//	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int Left = CurrentX - 1, Right = CurrentX + 1;	//	8邻域象素的坐标
						int Top = CurrentY - 1, Bottom = CurrentY + 1;
						if (Top >= 0)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Top * Stride + Left;			//	左上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;					//	这一点处理过了，这个算法其实就是区域生长非递归程序的变异
								}
							}
							int Index = Top * Stride + CurrentX;			//	上
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Top;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Top * Stride + Right;			//	右上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;
								}
							}
						}

						if (Left >= 0)										//	左
						{
							int Index = CurrentY * Stride + Left;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Left;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Right < Width)									//	右
						{
							int Index = CurrentY * Stride + Right;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Right;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Bottom < Height)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Bottom * Stride + Left;				//	左下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
							int Index = Bottom * Stride + CurrentX;				//	下
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Bottom;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Bottom * Stride + Right;			//	右下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
						}
						StartPos++;
					}
					//	EndPos表示的就是连续的特征点数量，如果小于设定的值，则把这些特征点赋值为非特征点
					if (EndPos <= Amount)
					{
						for (int K = 0; K <= EndPos; K++)
						{
							Dest[GrowQueueY[K] * Stride + GrowQueueX[K]] = 0;
						}
					}
				}
			}
		}
		//FreeMemroy:
		if (GrowQueueX != NULL)	std::free(GrowQueueX);
		if (GrowQueueY != NULL)	std::free(GrowQueueY);
		if (MagicFlag != NULL)	std::free(MagicFlag);
	}
	return Status;
}

void drawregion(cv::Mat& image, Region region) {
	for (int r = region.rowstart; r <= region.rowend; r++) {
		for (int cinfor = 0; cinfor < region.col_informations[r - region.rowstart].size(); cinfor += 2) {
			for (int c = region.col_informations[r - region.rowstart][cinfor]; c <= region.col_informations[r - region.rowstart][cinfor + 1]; c++) {
				image.at<uchar>(r, c) = 255;
			}
		}
	}
}


void seletshapeproto(vector<Region>& regions, cv::Mat& imagepattern, cv::Mat& imageresult) {
	for (int ind = 0; ind < regions.size(); ind++) {
		auto region = regions[ind];
		int Ifdrawed = 0;
		for (int r = region.rowstart; r <= region.rowend; r++) {
			for (int cinfor = 0; cinfor < region.col_informations[r - region.rowstart].size(); cinfor += 2) {
				for (int c = region.col_informations[r - region.rowstart][cinfor]; c <= region.col_informations[r - region.rowstart][cinfor + 1]; c++) {
					if (imagepattern.at<uchar>(r, c) > 0) {
						//绘制当前region并跳出开始处理下个region
						drawregion(imageresult, region);
						//
						Ifdrawed = 1;
						break;
					}
				}
				if (Ifdrawed == 1) {
					break;
				}
			}
			if (Ifdrawed == 1) {
				break;
			}
		}
	}
}


void seletshapeproto(vector<Region>& regions, cv::Mat& imagepattern, vector<Region>& regionsresult) {
	regionsresult.clear();
	//
	for (int ind = 0; ind < regions.size(); ind++) {
		auto region = regions[ind];
		int Ifdrawed = 0;
		for (int r = region.rowstart; r <= region.rowend; r++) {
			for (int cinfor = 0; cinfor < region.col_informations[r - region.rowstart].size(); cinfor += 2) {
				for (int c = region.col_informations[r - region.rowstart][cinfor]; c <= region.col_informations[r - region.rowstart][cinfor + 1]; c++) {
					if (imagepattern.at<uchar>(r, c) > 0) {
						//绘制当前region并跳出开始处理下个region
						regionsresult.push_back(region);
						//
						Ifdrawed = 1;
						break;
					}
				}
				if (Ifdrawed == 1) {
					break;
				}
			}
			if (Ifdrawed == 1) {
				break;
			}
		}
	}
}



inline void TM_Eigenvals(float *a, float Eigval[2], float Eigvec[2][2])
{
	//	derivatives
	//	fx = a[1], fy = a[2]
	//	fxy = a[4]
	//	fxx = 2 * a[3]
	//	fyy = 2 * a[5]
	float dfdrc = a[4];
	float dfdcc = a[3] * 2.0f;
	float dfdrr = a[5] * 2.0f;
	float theta, t, c, s, e1, e2, n1, n2; /* , phi; */

	//	Compute the eigenvalues and eigenvectors of the Hessian matrix. 
	if (dfdrc != 0.0f)
	{
		theta = 0.5f * (dfdcc - dfdrr) / dfdrc;
		t = 1.0f / (abs(theta) + sqrtf(theta*theta + 1.0f));
		if (theta < 0.0) t = -t;
		c = 1.0f / sqrtf(t*t + 1.0f);
		s = t * c;
		e1 = dfdrr - t * dfdrc;
		e2 = dfdcc + t * dfdrc;
	}
	else
	{
		c = 1.0f;
		s = 0.0f;
		e1 = dfdrr;
		e2 = dfdcc;
	}
	n1 = c;
	n2 = -s;

	//	If the absolute value of an eigenvalue is larger than the other, put that
	//	eigenvalue into first position.  If both are of equal absolute value, put
	//	the negative one first. 
	if (fabs(e1) > fabs(e2))
	{
		Eigval[0] = e1;
		Eigval[1] = e2;
		Eigvec[0][0] = n1;
		Eigvec[0][1] = n2;
		Eigvec[1][0] = -n2;
		Eigvec[1][1] = n1;
	}
	else if (fabs(e1) < fabs(e2))
	{
		Eigval[0] = e2;
		Eigval[1] = e1;
		Eigvec[0][0] = -n2;
		Eigvec[0][1] = n1;
		Eigvec[1][0] = n1;
		Eigvec[1][1] = n2;
	}
	else
	{
		if (e1 < e2)
		{
			Eigval[0] = e1;
			Eigval[1] = e2;
			Eigvec[0][0] = n1;
			Eigvec[0][1] = n2;
			Eigvec[1][0] = -n2;
			Eigvec[1][1] = n1;
		}
		else
		{
			Eigval[0] = e2;
			Eigval[1] = e1;
			Eigvec[0][0] = -n2;
			Eigvec[0][1] = n1;
			Eigvec[1][0] = n1;
			Eigvec[1][1] = n2;
		}
	}
}



inline void TM_Get2ndFacetModelIn3x3(float *Mag, float *T)
{
	T[0] = (-Mag[0] + 2.0f * Mag[1] - Mag[2] + 2.0f * Mag[3] + 5.0f * Mag[4] + 2.0f * Mag[5] - Mag[6] + 2.0f * Mag[7] - Mag[8]) / 9.0f;
	T[1] = (-Mag[0] + Mag[2] - Mag[3] + Mag[5] - Mag[6] + Mag[8]) / 6.0f;
	T[2] = (Mag[6] + Mag[7] + Mag[8] - Mag[0] - Mag[1] - Mag[2]) / 6.0f;
	T[3] = (Mag[0] - 2.0f * Mag[1] + Mag[2] + Mag[3] - 2.0f * Mag[4] + Mag[5] + Mag[6] - 2.0f * Mag[7] + Mag[8]) / 6.0f;
	T[4] = (-Mag[0] + Mag[2] + Mag[6] - Mag[8]) / 4.0f;
	T[5] = (Mag[0] + Mag[1] + Mag[2] - 2.0f * (Mag[3] + Mag[4] + Mag[5]) + Mag[6] + Mag[7] + Mag[8]) / 6.0f;
}


double normalizeAngle_0halfPI(double angle) {
	// 确保角度在 [0, 2π) 范围内
	while (angle < 0) angle += 2 * PI;
	while (angle >= 2 * PI) angle -= 2 * PI;

	// 如果角度大于 π/2，则将其映射到 [0, π/2]
	if (angle > halfPI) {
		if (angle <= PI) {
			angle = PI - angle;  // 映射到 [0, π/2]
		}
		else if (angle <= 3 * halfPI) {
			angle = angle - PI;  // 映射到 [0, π/2]
		}
		else {
			angle = 2 * PI - angle;  // 映射到 [0, π/2]
		}
	}

	return angle;
}

double normalizeAngle_0PI(double angle) {
	double pihigh = 3.141592653589794;
	double pilow = 3.141592653589792;
	double twopi = 3.141592653589793 * 2;

	while (angle < -pihigh) {
		angle += twopi;
	}
	while (angle > pilow) {
		angle -= twopi;
	}
	if (angle < 0) {
		angle += PI;
	}
	return angle;
}



int TM_GetSubPixelPos(unsigned char *Src, unsigned char *Canny, int Width, int Height, int Stride, vector<cv::Point2d>& contours, vector<float>&Angle)
{
	//////zhangyuandebugtest
	cv::Mat srcmat(Height, Width, CV_8UC1, Src, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny, Stride);



	int Channel = Stride / Width;
	if ((Src == NULL) || (Canny == NULL))						return 0;
	if ((Width <= 0) || (Height <= 0))							return 0;
	if (Channel != 1) 											return 0;
	int Status = 1;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned char));
	//	梯度的幅值，这里由于后续的亚像素计算需要高精度，因此需要用float类型来保存开平方的幅值
	float *Magnitude = (float *)malloc(Stride * Height * sizeof(float));




	cv::Mat Magnitudemat(Height, Width, CV_32FC1, Magnitude, Stride * 4);




	if ((RowCopy == NULL) || (Magnitude == NULL))
	{
		Status = 0;
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Magnitude != NULL)		std::free(Magnitude);
		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	std::memcpy(Second + Width + 1, Src + Width - 1, 1);
	std::memcpy(First, Second, Width + 2);												//	第一行和第二行一样
	std::memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, Width + 2);
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			std::memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}

		for (int X = 0; X < Width; X++)
		{
			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			//	计算严格意义的幅值
			LinePM[X] = sqrtf(DeriX * DeriX + DeriY * DeriY + 0.0f);
		}
	}






	//	计算Canny中有效的特征点数量
	int Amount = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePC = Canny + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePC[X] == 255)		Amount++;
		}
	}
	//	特征点数量为0，返回错误代码，这个也就没法继续去匹配了
	if (Amount == 0)
	{
		Status = 0;
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Magnitude != NULL)	std::free(Magnitude);
		return Status;
	}
	contours.resize(Amount);
	Angle.resize(Amount);

	float NeighbourMag[9], Temp[9];
	int Index = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePC = Canny + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePC[X] == 255)
			{
				//zhangyuantest
				//判断当前点八邻域内的轮廓点位置
				int X_ = X;
				int Y_ = Y;
				int Top = Y_ - 1 >= 0 ? Y_ - 1 : Y_;
				int Bottom = Y_ + 1 < Height ? Y_ + 1 : Y_;
				int Left = X_ - 1 >= 0 ? X_ - 1 : X_;
				int Right = X_ + 1 < Width ? X + 1 : X_;
				//
				NeighbourMag[0] = Magnitude[Top * Stride + Left];
				NeighbourMag[1] = Magnitude[Top * Stride + X];
				NeighbourMag[2] = Magnitude[Top * Stride + Right];
				NeighbourMag[3] = Magnitude[Y * Stride + Left];
				NeighbourMag[4] = Magnitude[Y * Stride + X];
				NeighbourMag[5] = Magnitude[Y * Stride + Right];
				NeighbourMag[6] = Magnitude[Bottom * Stride + Left];
				NeighbourMag[7] = Magnitude[Bottom * Stride + X];
				NeighbourMag[8] = Magnitude[Bottom * Stride + Right];
				TM_Get2ndFacetModelIn3x3(NeighbourMag, Temp);

				// Hessian eigen vector 
				float Eigvec[2][2], Eigval[2];
				TM_Eigenvals(Temp, Eigval, Eigvec);
				float T = 0.0f, Ny = Eigvec[0][0], Nx = Eigvec[0][1];
				if (Eigval[0] < 0.0f)                // && Eigval[1] > 0.0f
				{
					float Rx = Temp[1];
					float Ry = Temp[2];
					float Rxy = Temp[4];
					float Rxx = Temp[3] * 2.0f;
					float Ryy = Temp[5] * 2.0f;
					//
					float denominator = Rxx * Nx * Nx + 2.0f * Rxy * Nx * Ny + Ryy * Ny * Ny;
					if (fabs(denominator) < Accurateness) {
						T = 0.0f;  // 或者其他处理方式，避免数值不稳定
						//
						cannymat.at<uchar>(Y, X) = 0;
						continue;
					}
					else {
						T = -(Rx * Nx + Ry * Ny) / denominator;
					}
				}
				float Px = Nx * T, Py = Ny * T;
				//	保存向量的坐标和角度【归一化到0到PI之间】
				Angle[Index] = normalizeAngle_0halfPI(atan2(Nx, -Ny));		//	这里的Nx,Ny源代码是写反了的		vector2angle(ny, nx);
				contours[Index].x = (float)X_;
				contours[Index].y = (float)Y_;
				//PointX[Index] = (float)X_ + 0.5;
				//PointY[Index] = (float)Y_ + 0.5;
				//
				if (
					//(TM_AbsF(Px) <= 1.0f || TM_AbsF(Py) <= 1.0f) &&
					(abs(Px) < 1.0f && abs(Py) < 1.0f))
				{
					contours[Index].x += Px;
					contours[Index].y += Py;
					Index++;
				}
				else {
					cannymat.at<uchar>(Y, X) = 0;
				}
			}
		}
	}


	//
	Amount = Index;
	contours.resize(Amount);
	Angle.resize(Amount);


	//FreeMemory:
	if (RowCopy != NULL)		std::free(RowCopy);
	if (Magnitude != NULL)		std::free(Magnitude);
	//	状态不为0，则表示前面某个步骤有错误，那么如果下面的内存对象已经分配了内存，则需要释放他们
	if (Status != 1)
	{
	}
	return Status;
}





int main000() {
	//【0】
	InsDetectMETHole tool;
	Getcontours insgetcontoursobject;
	//【1】读图
	vector<cv::Mat> inputimages;
	//
	string path = "E:/测试图像/20241121电极布阵列/重复精度测试/";
	std::vector<cv::String> image_files;
	std::string pattern_bmp = path + "*.jpg";   //pathbase
	cv::glob(pattern_bmp, image_files);
	//
	if (image_files.size()==0) {
		return false;
	}
	//
	for (const auto& entry : image_files) {
		cv::Mat imagetemp = cv::imread(entry, 0);
		inputimages.push_back(imagetemp);
	}
	//
	int height = inputimages[0].rows;
	int width = inputimages[0].cols;



	//【2】
	int binarythresh = 100;
	int areathre = 100;
	int disthrelow = 60;
	int disthrehigh = 100;
	double angleReference = DEG2RAD(45);
	int bordershieldsize = 10;
	int resultacceptrange = 20;
	//
	vector<cv::Point2d> RightCenters;
	vector<cv::Point2d>LossCenters;
	vector<cv::Point2d>WrongCenters;
	vector<cv::Point2d>StandardCenters;
	vector<int> Labelsofcontours;
	vector<InsLine> lines;
	vector<vector<cv::Point>> contoursselect;
	vector<cv::Vec2i> RightCenters_labels;
	vector<cv::Vec2i> LossCenters_labels;
	vector<cv::Vec2i> StandardCenters_labels;
	//
	vector<int> RightCentersIndex;
	vector<int> WrongCentersIndex;
	//
	int Ifcountfitcircle = 1;
	vector<InsCircle> fitcircles;
	int Ifcountoutercircle = 1;
	vector<InsCircle> outercircles;
	int Ifcountinnercircle = 0;
	vector<InsCircle> innercircles;
	//
	int Ifcountminarearectangle = 0;
	vector<InsRectangleAffine> minareaboundingboxes;
	int Ifcountboundingbox = 0;
	vector<InsRectangle> boundingboxes;



	//【3】
	vector<vector<double>> radiusfitter(inputimages.size());
	vector<vector<double>> radiusouter(inputimages.size());
	//vector<vector<double>> radiusinner(inputimages.size());\
	//
	cv::Mat compareacircles_fitter;
	cv::cvtColor(inputimages[0], compareacircles_fitter, cv::COLOR_BayerGR2BGR);
	cv::Mat compareacircles_outer;
	cv::cvtColor(inputimages[0], compareacircles_outer, cv::COLOR_BayerGR2BGR);
	//
	cv::Mat element = cv::getStructuringElement(1, cv::Size(5, 5));
	//
	for (int i = 0; i < inputimages.size(); i++) {
		auto tm0 = insTime(0);
		//【3-1】提孔
		//[实现1]单阈值
		cv::Mat imagethresh;
		cv::threshold(inputimages[i], imagethresh, binarythresh, 255, cv::THRESH_BINARY_INV);   ///150
		TM_ClearComponentLessThanSpecificSize(imagethresh.data, imagethresh.data, imagethresh.cols,
			imagethresh.rows, imagethresh.step, areathre);
		vector<vector<cv::Point>> contours;
		cv::findContours(imagethresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
		//
		std::vector<Region> connectionsimagethresh;
		insgetcontoursobject.GetConnections_FromBinaryImage(imagethresh, connectionsimagethresh, 0, 0, -1);
		//
		cv::Mat imagethreshdilate;
		cv::dilate(imagethresh, imagethreshdilate, 30);
		std::vector<Region> connectionsimagethreshdilate;
		insgetcontoursobject.GetConnections_FromBinaryImage(imagethreshdilate, connectionsimagethreshdilate, 0, 0, -1);
		//
		contoursselect.clear();
		//
		for (int a = 0; a < connectionsimagethreshdilate.size(); a++) {
			vector<cv::Point> contour;
			Region& region = connectionsimagethreshdilate[a];

			for (int j = 0; j < connectionsimagethresh.size(); j++) {
				//
				Region& region2 = connectionsimagethresh[j];
				//有没有行上的交集
				if (region2.rowstart > region.rowend || region2.rowend < region.rowstart) {
					continue;
				}
				//遍历有交集的行，判断对应行上列有没有交集
				int flagintersection = 0;
				for (int r1 = region.rowstart; r1 <= region.rowend; r1++) {
					for (int r2 = region2.rowstart; r2 <= region2.rowend; r2++) {
						if (r1 == r2) {
							//开始判断列
							for (int cf1 = 0; cf1 < region.col_informations[r1 - region.rowstart].size(); cf1 += 2) {
								for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2.rowstart].size(); cf2 += 2) {
									if (region.col_informations[r1 - region.rowstart][cf1] <= region2.col_informations[r2 - region2.rowstart][cf2 + 1] &&
										region.col_informations[r1 - region.rowstart][cf1 + 1] >= region2.col_informations[r2 - region2.rowstart][cf2]
										) {
										flagintersection = 1;
										break;
									}
								}
								if (flagintersection == 1) {
									break;
								}
							}
							if (flagintersection == 1) {
								break;
							}
						}
					}
					if (flagintersection == 1) {
						break;
					}
				}
				if (flagintersection == 1) {
					////转轮廓1
					//vector<vector<cv::Point>> contour_;
					//insgetcontoursobject.GetContourByRegion(region2, contour_, 0, 0);
					//if (contour_.size() > 0) {
					//	contour.insert(contour.end(), contour_[0].begin(), contour_[0].end());
					//}

					//转轮廓2
					vector<cv::Point> contour_;
					insgetcontoursobject.TransToRegion_Points(region2, contour_);
					if (contour_.size() > 0) {
						contour.insert(contour.end(), contour_.begin(), contour_.end());
					}
				}
			}
			//
			contoursselect.push_back(contour);

		}



		cv::Mat displaycolorcontours;
		cv::cvtColor(inputimages[i], displaycolorcontours, cv::COLOR_BayerGR2BGR);
		cv::drawContours(displaycolorcontours, contoursselect,-1,cv::Scalar(0,0,255));

		////
		//contoursselect.clear();
		//for (int i = 0; i < contours.size(); i++) {
		//	if (cv::contourArea(contours[i]) > areathre) {
		//		contoursselect.push_back(contours[i]);
		//	}
		//}


	


		//【3-2】运行
		tool.Run(inputimages[i], contoursselect, disthrelow, disthrehigh, angleReference, bordershieldsize, resultacceptrange,
			Labelsofcontours,
			RightCenters, RightCenters_labels, RightCentersIndex,
			LossCenters, LossCenters_labels,
			WrongCenters, WrongCentersIndex,
			StandardCenters, StandardCenters_labels,
			lines,
			Ifcountfitcircle, fitcircles,
			Ifcountoutercircle, outercircles,
			Ifcountinnercircle, innercircles,
			Ifcountminarearectangle,minareaboundingboxes,
		    Ifcountboundingbox , boundingboxes
		);


		//【3】整理数据
		for (int j = 0; j < fitcircles.size(); j++) {
			radiusfitter[i].push_back(fitcircles[j].radius);
			radiusouter[i].push_back(outercircles[j].radius);
		}
		//
		//cv::drawContours(compareacircles_fitter, contoursselect, -1, cv::Scalar(0, 0, 255));
		for (int j = 0; j < fitcircles.size(); j++) {
			DrawCircleIns_color(compareacircles_fitter, fitcircles[j], cv::Scalar(0, 255, 0));
		}
		//cv::drawContours(compareacircles_outer, contoursselect, -1, cv::Scalar(0, 0, 255));
		for (int j = 0; j < outercircles.size(); j++) {
			DrawCircleIns_color(compareacircles_outer, outercircles[j], cv::Scalar(0, 255, 0));
		}
		//
		insInfo("runins用时, %.3f ms", insTime2(&tm0));
	}
	//
	for (int i = 0; i < StandardCenters.size(); i++) {
		cv::putText(compareacircles_fitter, "(" + to_string((int)StandardCenters_labels[i][0]) + "," +
			to_string((int)StandardCenters_labels[i][1]) + ")", cv::Point(StandardCenters[i].x + 10, StandardCenters[i].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
		cv::putText(compareacircles_outer, "(" + to_string((int)StandardCenters_labels[i][0]) + "," +
			to_string((int)StandardCenters_labels[i][1]) + ")", cv::Point(StandardCenters[i].x + 10, StandardCenters[i].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);

	}


	//【4】数据分析

	





	//【4】结果显示
	//[1]
	cv::Mat displayresult;
	cv::cvtColor(inputimages.back(), displayresult, cv::COLOR_BayerGR2BGR);
	for (int i = 0; i < lines.size(); i++) {
		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
	}
	//[2]
	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);
	//
	//cv::drawContours(displayresult, contoursselect, -1, cv::Scalar(0, 0, 255), 1);

	////[3]
	for (int a = 0; a < StandardCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
			to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
	}
	//for (int a = 0; a < RightCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
	//		to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
	//}
	//for (int a = 0; a < LossCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
	//		to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
	//}
	////
	//for (int a = 0; a < fitcircles.size(); a++) {
	//	DrawCircleIns_color(displayresult, fitcircles[a], cv::Scalar(0, 255, 255));
	//}
	//for (int a = 0; a < outercircles.size(); a++) {
	//	DrawCircleIns_color(displayresult, outercircles[a], cv::Scalar(255, 255, 0));
	//}

	//cv::imwrite("dianjibutest.bmp", displayresult);


	//【display2】
	cv::Mat displayresult1;
	cv::cvtColor(inputimages.back(), displayresult1, cv::COLOR_BayerGR2BGR);
	//
	cv::drawContours(displayresult1, contoursselect, -1, cv::Scalar(0, 0, 255), 1);
	//
	for (int a = 0; a < fitcircles.size(); a++) {
		DrawCircleIns_color(displayresult1, fitcircles[a], cv::Scalar(0, 255, 255));
	}
	for (int a = 0; a < outercircles.size(); a++) {
		DrawCircleIns_color(displayresult1, outercircles[a], cv::Scalar(255, 255, 0));
	}
	for (int a = 0; a < innercircles.size(); a++) {
		DrawCircleIns_color(displayresult1, innercircles[a], cv::Scalar(255, 0, 255));
	}

	return 1;
}


int main111() {
	string path = "E:/测试图像/20241121电极布阵列/testimage.bmp";
	path = "E:/测试图像/20241121电极布阵列/images2/3 RGB合成图 15ms A面(曲率去噪）.bmp";
	path = "E:/测试图像/20241121电极布阵列/images3/1125/Pic_2024_11_25_172248_6.bmp";
	path = "E:/测试图像/20241121电极布阵列/重复精度测试/1.jpg";
	path = "E:/测试图像/20241121电极布阵列/200x MET images/双面B/6.jpg";

	cv::Mat imageinput = cv::imread(path, 0);
	InsMath insmathobject;
	//
	//
	int height = imageinput.rows;
	int width = imageinput.cols;
	//
	int binarythreshlow = 35;
	int binarythreshhigh = 70;

	int areathresh = 100;
	int radiusreference = 50;
	//
	int disthrelow = 1;
	int disthrehigh = 500;
	double angleReference = DEG2RAD(45);
	int bordershieldsize = 10;
	int resultacceptrange = 20;
	//
	int unionsize = 1;
	//
	vector<cv::Point2d> RightCenters;
	vector<cv::Point2d>LossCenters;
	vector<cv::Point2d>WrongCenters;
	vector<cv::Point2d>StandardCenters;
	vector<int> Labelsofcontours;
	vector<InsLine> lines;



	//////////////////////////////【1】方法1
	////【1】blob
	//cv::Mat imagethresh;
	//cv::threshold(imageinput, imagethresh, binarythresh,255,cv::THRESH_BINARY_INV);   ///150
	//vector<vector<cv::Point>> contours;
	//cv::findContours(imagethresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE);
	//vector<vector<cv::Point>> contoursselect;
	//vector<cv::Point2d> center_contoursselect;
	//for (int i = 0; i < contours.size(); i++) {
	//	if (cv::contourArea(contours[i]) > areathre) {
	//		contoursselect.push_back(contours[i]);
	//		//
	//		cv::Moments mu = cv::moments(contours[i]);
	//		center_contoursselect.emplace_back(mu.m10 / mu.m00, mu.m01 / mu.m00);
	//	}
	//}
	////【2】
	//cv::Mat displaycolor;
	//cv::cvtColor(imageinput, displaycolor, cv::COLOR_BayerGR2BGR);
	//DrawCrosses(displaycolor, center_contoursselect, 45, 20, cv::Scalar(0, 0, 255));
 //   //【3】
	////
	//auto tm0 = insTime(0);
	////
	////[1]
	////bool F = DetectMEThole2(imageinput, center_contoursselect, disthrelow, disthrehigh, angleReference, bordershieldsize, resultacceptrange,
	////	RightCenters, LossCenters, WrongCenters, StandardCenters, Labelsofcontours, lines);
	////[2]
	//InsDetectMETHole tool;
	//tool.Run(height, width, center_contoursselect, disthrelow, disthrehigh, angleReference, bordershieldsize, resultacceptrange,
	//	RightCenters, LossCenters, WrongCenters, StandardCenters, Labelsofcontours, lines);
	////
	//insInfo("runcv用时, %.3f ms", insTime2(&tm0));






	//【2】
	InsDetectMETHole tool;
	vector<vector<cv::Point>> contoursselect;
	vector<cv::Vec2i> RightCenters_labels;
	vector<cv::Vec2i> LossCenters_labels;
	vector<cv::Vec2i> StandardCenters_labels;
	//
	vector<int> RightCentersIndex;
	vector<int> WrongCentersIndex;
	//
	int Ifcountfitcircle=1;
	vector<InsCircle> fitcircles;
	int Ifcountoutercircle=1;
	vector<InsCircle> outercircles;
	int Ifcountinnercircle=0;
	vector<InsCircle> innercircles;
	//
	int Ifcountminarearectangle = 0;
	vector<InsRectangleAffine> minareaboundingboxes;
	int Ifcountboundingbox = 0;
	vector<InsRectangle> boundingboxes;
	//
	auto tm0 = insTime(0);


	int flag0 = tool.Run_union(imageinput, binarythreshlow, binarythreshhigh, areathresh, disthrelow, disthrehigh,
		radiusreference, angleReference, bordershieldsize, resultacceptrange, unionsize,
		contoursselect, Labelsofcontours,
		RightCenters, RightCenters_labels, RightCentersIndex,
		LossCenters, LossCenters_labels,
		WrongCenters, WrongCentersIndex,
		StandardCenters, StandardCenters_labels,
		lines,
		Ifcountfitcircle, fitcircles,
		Ifcountoutercircle, outercircles,
		Ifcountinnercircle, innercircles,
		Ifcountminarearectangle, minareaboundingboxes,
		Ifcountboundingbox, boundingboxes
	);

	insInfo("runcv用时, %.3f ms", insTime2(&tm0));





	//【4】结果显示
	//[1]
	cv::Mat displayresult;
	cv::cvtColor(imageinput, displayresult, cv::COLOR_BayerGR2BGR);
	for (int i = 0; i < lines.size(); i++) {
		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
	}
	//[2]
	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);
	//
	//cv::drawContours(displayresult, contoursselect, -1, cv::Scalar(0, 0, 255), 1);

	////[3]
	for (int a = 0; a < StandardCenters.size(); a++) {
		cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," + 
			to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
	}
	//for (int a = 0; a < RightCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
	//		to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
	//}
	//for (int a = 0; a < LossCenters.size(); a++) {
	//	cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
	//		to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
	//}
	////
	//for (int a = 0; a < fitcircles.size(); a++) {
	//	DrawCircleIns_color(displayresult, fitcircles[a], cv::Scalar(0, 255, 255));
	//}
	//for (int a = 0; a < outercircles.size(); a++) {
	//	DrawCircleIns_color(displayresult, outercircles[a], cv::Scalar(255, 255, 0));
	//}

	//cv::imwrite("dianjibutest.bmp", displayresult);


	//【display2】
	cv::Mat displayresult1;
	cv::cvtColor(imageinput, displayresult1, cv::COLOR_BayerGR2BGR);
	//
	//cv::drawContours(displayresult1, contoursselect,-1,cv::Scalar(0,0,255),1);
	//
	for (int a = 0; a < fitcircles.size(); a++) {
		DrawCircleIns_color(displayresult1, fitcircles[a],cv::Scalar(0,255,255));
	}
	for (int a = 0; a < outercircles.size(); a++) {
		DrawCircleIns_color(displayresult1, outercircles[a], cv::Scalar(255, 255, 0));
	}
	for (int a = 0; a < innercircles.size(); a++) {
		DrawCircleIns_color(displayresult1, innercircles[a], cv::Scalar(255, 0, 255));
	}

	return 1;
}



//int main222() {
//	//【0】
//	InsDetectMETHole tool;
//	Getcontours insgetcontoursobject;
//	//【1】读图
//	vector<cv::Mat> inputimages;
//	//
//	string path = "E:/测试图像/20241121电极布阵列/重复精度测试/";
//	std::vector<cv::String> image_files;
//	std::string pattern_bmp = path + "*.jpg";   //pathbase
//	cv::glob(pattern_bmp, image_files);
//	//
//	if (image_files.size() == 0) {
//		return false;
//	}
//	//
//	for (const auto& entry : image_files) {
//		cv::Mat imagetemp = cv::imread(entry, 0);
//		inputimages.push_back(imagetemp);
//	}
//	//
//	int height = inputimages[0].rows;
//	int width = inputimages[0].cols;
//
//
//
//	//【2】
//	int binarythresh = 100;
//	int areathre = 100;
//	int disthrelow = 60;
//	int disthrehigh = 100;
//	double angleReference = DEG2RAD(45);
//	int bordershieldsize = 10;
//	int resultacceptrange = 20;
//	//
//	vector<cv::Point2d> RightCenters;
//	vector<cv::Point2d>LossCenters;
//	vector<cv::Point2d>WrongCenters;
//	vector<cv::Point2d>StandardCenters;
//	vector<int> Labelsofcontours;
//	vector<InsLine> lines;
//	vector<vector<cv::Point>> contoursselect;
//	vector<cv::Vec2i> RightCenters_labels;
//	vector<cv::Vec2i> LossCenters_labels;
//	vector<cv::Vec2i> StandardCenters_labels;
//	//
//	vector<int> RightCentersIndex;
//	vector<int> WrongCentersIndex;
//	//
//	int Ifcountfitcircle = 1;
//	vector<InsCircle> fitcircles;
//	int Ifcountoutercircle = 1;
//	vector<InsCircle> outercircles;
//	int Ifcountinnercircle = 0;
//	vector<InsCircle> innercircles;
//	//
//	int Ifcountminarearectangle = 0;
//	vector<InsRectangleAffine> minareaboundingboxes;
//	int Ifcountboundingbox = 0;
//	vector<InsRectangle> boundingboxes;
//
//
//
//	//【3】
//	vector<vector<double>> radiusfitter(inputimages.size());
//	vector<vector<double>> radiusouter(inputimages.size());
//	//vector<vector<double>> radiusinner(inputimages.size());\
//	//
//	cv::Mat compareacircles_fitter;
//	cv::cvtColor(inputimages[0], compareacircles_fitter, cv::COLOR_BayerGR2BGR);
//	cv::Mat compareacircles_outer;
//	cv::cvtColor(inputimages[0], compareacircles_outer, cv::COLOR_BayerGR2BGR);
//	//
//	cv::Mat element = cv::getStructuringElement(1, cv::Size(5, 5));
//	//
//	for (int i = 0; i < inputimages.size(); i++) {
//		auto tm0 = insTime(0);
//		
//
//		tool.Run_union(inputimages[i], binarythresh,areathre,disthrelow, disthrehigh, angleReference, bordershieldsize, resultacceptrange,
//			contoursselect, Labelsofcontours,
//			RightCenters, RightCenters_labels, RightCentersIndex,
//			LossCenters, LossCenters_labels,
//			WrongCenters, WrongCentersIndex,
//			StandardCenters, StandardCenters_labels,
//			lines,
//			Ifcountfitcircle, fitcircles,
//			Ifcountoutercircle, outercircles,
//			Ifcountinnercircle, innercircles,
//			Ifcountminarearectangle, minareaboundingboxes,
//			Ifcountboundingbox, boundingboxes
//		);
//
//
//		//【3】整理数据
//		for (int j = 0; j < fitcircles.size(); j++) {
//			radiusfitter[i].push_back(fitcircles[j].radius);
//			radiusouter[i].push_back(outercircles[j].radius);
//		}
//		//
//		//cv::drawContours(compareacircles_fitter, contoursselect, -1, cv::Scalar(0, 0, 255));
//		for (int j = 0; j < fitcircles.size(); j++) {
//			DrawCircleIns_color(compareacircles_fitter, fitcircles[j], cv::Scalar(0, 255, 0));
//		}
//		//cv::drawContours(compareacircles_outer, contoursselect, -1, cv::Scalar(0, 0, 255));
//		for (int j = 0; j < outercircles.size(); j++) {
//			DrawCircleIns_color(compareacircles_outer, outercircles[j], cv::Scalar(0, 255, 0));
//		}
//		//
//		insInfo("runins用时, %.3f ms", insTime2(&tm0));
//	}
//	//
//	for (int i = 0; i < StandardCenters.size(); i++) {
//		cv::putText(compareacircles_fitter, "(" + to_string((int)StandardCenters_labels[i][0]) + "," +
//			to_string((int)StandardCenters_labels[i][1]) + ")", cv::Point(StandardCenters[i].x + 10, StandardCenters[i].y + 10),
//			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
//		cv::putText(compareacircles_outer, "(" + to_string((int)StandardCenters_labels[i][0]) + "," +
//			to_string((int)StandardCenters_labels[i][1]) + ")", cv::Point(StandardCenters[i].x + 10, StandardCenters[i].y + 10),
//			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
//
//	}
//
//
//	//【4】数据分析
//
//
//
//
//
//
//
//	//【4】结果显示
//	//[1]
//	cv::Mat displayresult;
//	cv::cvtColor(inputimages.back(), displayresult, cv::COLOR_BayerGR2BGR);
//	for (int i = 0; i < lines.size(); i++) {
//		DrawLineIns_color(displayresult, lines[i], cv::Scalar(255, 0, 0));
//	}
//	//[2]
//	DrawCrosses(displayresult, RightCenters, 45, 20, cv::Scalar(0, 255, 0));
//	DrawCrosses(displayresult, LossCenters, 45, 20, cv::Scalar(0, 255, 255), 3);
//	DrawCrosses(displayresult, WrongCenters, 45, 20, cv::Scalar(0, 0, 255), 3);
//	//
//	//cv::drawContours(displayresult, contoursselect, -1, cv::Scalar(0, 0, 255), 1);
//
//	////[3]
//	for (int a = 0; a < StandardCenters.size(); a++) {
//		cv::putText(displayresult, "(" + to_string((int)StandardCenters_labels[a][0]) + "," +
//			to_string((int)StandardCenters_labels[a][1]) + ")", cv::Point(StandardCenters[a].x + 10, StandardCenters[a].y + 10),
//			cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(255, 0, 0), 0.5);
//	}
//	//for (int a = 0; a < RightCenters.size(); a++) {
//	//	cv::putText(displayresult, "(" + to_string((int)RightCenters_labels[a][0]) + "," +
//	//		to_string((int)RightCenters_labels[a][1]) + ")", cv::Point(RightCenters[a].x + 10, RightCenters[a].y + 10),
//	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 0), 0.5);
//	//}
//	//for (int a = 0; a < LossCenters.size(); a++) {
//	//	cv::putText(displayresult, "(" + to_string((int)LossCenters_labels[a][0]) + "," +
//	//		to_string((int)LossCenters_labels[a][1]) + ")", cv::Point(LossCenters[a].x + 10, LossCenters[a].y + 10),
//	//		cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(0, 255, 255), 0.5);
//	//}
//	////
//	//for (int a = 0; a < fitcircles.size(); a++) {
//	//	DrawCircleIns_color(displayresult, fitcircles[a], cv::Scalar(0, 255, 255));
//	//}
//	//for (int a = 0; a < outercircles.size(); a++) {
//	//	DrawCircleIns_color(displayresult, outercircles[a], cv::Scalar(255, 255, 0));
//	//}
//
//	//cv::imwrite("dianjibutest.bmp", displayresult);
//
//
//	//【display2】
//	cv::Mat displayresult1;
//	cv::cvtColor(inputimages.back(), displayresult1, cv::COLOR_BayerGR2BGR);
//	//
//	cv::drawContours(displayresult1, contoursselect, -1, cv::Scalar(0, 0, 255), 1);
//	//
//	for (int a = 0; a < fitcircles.size(); a++) {
//		DrawCircleIns_color(displayresult1, fitcircles[a], cv::Scalar(0, 255, 255));
//	}
//	for (int a = 0; a < outercircles.size(); a++) {
//		DrawCircleIns_color(displayresult1, outercircles[a], cv::Scalar(255, 255, 0));
//	}
//	for (int a = 0; a < innercircles.size(); a++) {
//		DrawCircleIns_color(displayresult1, innercircles[a], cv::Scalar(255, 0, 255));
//	}
//
//	return 1;
//}




std::vector<cv::Point> points_RotatedRecti(cv::RotatedRect rect) {
	std::vector<cv::Point> Points(4);
	//
	double _angle = rect.angle * CV_PI / 180.;   //cv::RotatedRect的angle为角度，此处强转为rad
	float b = (float)cos(_angle)*0.5f;
	float a = (float)sin(_angle)*0.5f;
	Points[0].x = rect.center.x - a * rect.size.height - b * rect.size.width;
	Points[0].y = rect.center.y + b * rect.size.height - a * rect.size.width;
	Points[1].x = rect.center.x + a * rect.size.height - b * rect.size.width;
	Points[1].y = rect.center.y - b * rect.size.height - a * rect.size.width;
	Points[2].x = 2 * rect.center.x - Points[0].x;
	Points[2].y = 2 * rect.center.y - Points[0].y;
	Points[3].x = 2 * rect.center.x - Points[1].x;
	Points[3].y = 2 * rect.center.y - Points[1].y;
	//
	return Points;
}

// 获取与直线垂直的单位向量
cv::Point2d getPerpendicularDirection(double angle) {
	double perpAngle = angle + halfPI;  // 垂直方向角度 = 角度 + 90度
	return cv::Point2d(cos(perpAngle), sin(perpAngle));  // 计算单位向量
}

// 沿着垂直方向平移直线n个像素
InsLine moveLineAlongPerpendicular_add(InsLine& line, double n) {
	InsLine result;
	cv::Point2d perpDirection = getPerpendicularDirection(line.angle);  // 获取垂直方向的单位向量
	result.start.x = line.start.x + perpDirection.x * n;
	result.start.y = line.start.y + perpDirection.y * n;
	result.angle = line.angle;
	return result;
}

// 沿着垂直方向平移直线n个像素
InsLine moveLineAlongPerpendicular_sub(InsLine& line, double n) {
	InsLine result;
	cv::Point2d perpDirection = getPerpendicularDirection(line.angle);  // 获取垂直方向的单位向量
	result.start.x = line.start.x - perpDirection.x * n;
	result.start.y = line.start.y - perpDirection.y * n;
	result.angle = line.angle;
	return result;
}

int main333() {
	string path = "E:/测试图像/20241121电极布阵列/testimage.bmp";
	path = "E:/测试图像/20241121电极布阵列/images2/3 RGB合成图 15ms A面(曲率去噪）.bmp";
	path = "E:/测试图像/20241121电极布阵列/images3/1125/Pic_2024_11_25_172248_6.bmp";
	path = "E:/测试图像/20241121电极布阵列/重复精度测试/1.jpg";
	path = "E:/测试图像/20241121电极布阵列/Mold间距测量图.bmp";
	path = "E:/测试图像/20241121电极布阵列/200x MET images/双面B/1.jpg";

	//
	cv::Mat imageinput = cv::imread(path, 0);
	InsMath insmathobject;
	InsDetectMETHole tool;
	//
	int height = imageinput.rows;
	int width = imageinput.cols;



	//【1】提取空白区
	int binarythresh = 100;
	int areathresh = 200;
	int pitchsize = 85;
	double radiusreference=40;
	double angleReference = DEG2RAD(45);
	//
	InsLine line1result, line2result;
	cv::Point point1result,point2result;
	double IntervalWidth;
	tool.countIntervalWidth(imageinput, binarythresh, areathresh, pitchsize, radiusreference,angleReference,
		line1result, line2result, point1result, point2result, IntervalWidth);
	//
	cv::Mat imagedisplay;
	cv::cvtColor(imageinput, imagedisplay,cv::COLOR_GRAY2BGR);
	DrawLineIns_color_thick(imagedisplay, line1result, cv::Scalar(0, 255, 0),5);
	DrawLineIns_color_thick(imagedisplay, line2result, cv::Scalar(0, 255, 0),5);
	DrawCross(imagedisplay, point1result,45,20, cv::Scalar(0, 0, 255),5);
	DrawCross(imagedisplay, point2result, 45, 20, cv::Scalar(0, 0, 255), 5);
	cv::line(imagedisplay, point1result, point2result, cv::Scalar(0, 0, 255), 3);
	cv::putText(imagedisplay, "IntervalWidth:" + to_string((double)IntervalWidth) , cv::Point(point1result.x -500, point1result.y -500),
				cv::FONT_HERSHEY_SIMPLEX, 5, cv::Scalar(0, 0, 255), 2);


	return 1;
}