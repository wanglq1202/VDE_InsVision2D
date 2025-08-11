#include"pch.h"
#include"InsVision2DBase.h"
#include"DistanceLineEllipse.h"
//#include <emmintrin.h>

InsVision2DBase::InsVision2DBase() {
	IfFast = 0;  //默认不启动加速模式
}

InsVision2DBase::~InsVision2DBase() {
	// 析构函数的实现
}





//【稳定版本】标准实现
//bool  InsVision2DBase::CreateMaskCut(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
//	this->flagMask = 1;
//	//
//	double x = ellipse.Center.x;
//	double y = ellipse.Center.y;
//	double radiusL = ellipse.RadiusL;
//	double radiusS = ellipse.RadiusS;
//	double angle = RAD2DEG(ellipse.angle);
//	//double angle = 156.7083;
//	//
//	if (1) {   //flag != 0
//
//		double start, time1, time2, time3, time4;
//		start = static_cast<double>(getTickCount());
//
//		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
//		double Minx, Miny, Maxx, Maxy;
//		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
//		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
//		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
//		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
//
//
//
//		//[3]生成第一版mask图
//		offsetMaskCut_x = max(0.0, floor(Minx));
//		offsetMaskCut_y = max(0.0, floor(Miny));
//		//2024.01.08
//		Maxy = min(height, (int)ceil(Maxy));
//		Maxx = min(width, (int)ceil(Maxx));
//		//
//		ImageMaskCut = cv::Mat(ceil(Maxy) - offsetMaskCut_y, ceil(Maxx) - offsetMaskCut_x, CV_8UC1, Scalar(0));
//		cv::Point2d offset(offsetMaskCut_x, offsetMaskCut_y);
//
//
//
//		////testcode
//		//cv::ellipse(ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, FILLED);
//
//
//
//
//		//[4]绘制椭圆
//		//获取所有临近边缘的点
//		cv::ellipse(ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, 3, LINE_8);
//
//		time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//		start = static_cast<double>(getTickCount());
//
//
//		vector<cv::Point> ellipsecontour;
//		//
//		float cosangle = cos(ellipse.angle);
//		float sinangle = sin(ellipse.angle);
//		float centerx = ellipse.Center.x - 0.5 - offset.x;
//		float centery = ellipse.Center.y - 0.5 - offset.y;
//		float rlmulrl = ellipse.RadiusL * ellipse.RadiusL;
//		float rsmulrs = ellipse.RadiusS * ellipse.RadiusS;
//		float rl = ellipse.RadiusL;
//		float rs = ellipse.RadiusS;
//		float deltax, deltay, x1, y1;
//		//
//		int height = ImageMaskCut.rows;
//		int width = ImageMaskCut.cols;
//
//
//		////【原始实现1】
//		//float* deltaxc = new float[width];
//		//float* _deltaxs = new float[width];
//		//for (int c = 0; c < width; c++) {
//		//	deltaxc[c] = (c - centerx)*cosangle;
//		//	_deltaxs[c] = -(c - centerx)*sinangle;
//		//}
//		////
//		//for (int r = 0; r < height; r++) {
//		//	uchar* data = ImageMaskCut.ptr<uchar>(r);
//		//	float deltays = (r - centery) * sinangle;
//		//	float deltayc = (r - centery)  * cosangle;
//		//	for (int c = 0; c < width; c++) {
//		//		if (data[c] != 0) {
//		//			x1 = deltaxc[c] + deltays;
//		//			y1 = _deltaxs[c] + deltayc;
//		//			//
//		//			if ((x1 * x1) / rlmulrl + (y1 * y1) / rsmulrs > 1.0) {
//		//				//记录不在椭圆内部的点
//		//				ellipsecontour.emplace_back(c,r);
//		//			}
//		//		}
//		//	}
//		//}
//		//delete[] deltaxc;
//		//delete[] _deltaxs;
//
//
//
//		//【原始实现2】
//		float* deltaxc = new float[width];
//		float* _deltaxs = new float[width];
//		for (int c = 0; c < width; c++) {
//			deltaxc[c] = (c - centerx)*cosangle;
//			_deltaxs[c] = -(c - centerx)*sinangle;
//		}
//		//
//		for (int r = 0; r < height; r++) {
//			uchar* data = ImageMaskCut.ptr<uchar>(r);
//			float deltays = (r - centery) * sinangle;
//			float deltayc = (r - centery)  * cosangle;
//			for (int c = 0; c < width; c++) {
//				if (data[c] != 0) {
//					x1 = (deltaxc[c] + deltays)/rl;
//					y1 = (_deltaxs[c] + deltayc)/rs;
//					//
//					if (x1*x1 + y1*y1 > 1.0) {
//						//记录不在椭圆内部的点
//						ellipsecontour.emplace_back(c, r);
//					}
//				}
//			}
//		}
//		delete[] deltaxc;
//		delete[] _deltaxs;
//
//
//
//
//
//		time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//		start = static_cast<double>(getTickCount());
//
//		//绘制填充椭圆
//		cv::ellipse(ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, FILLED);
//
//
//
//		time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//		start = static_cast<double>(getTickCount());
//
//
//
//		//[5]去除界外点
//		if (ellipse.RadiusL > Accurateness && ellipse.RadiusS > Accurateness) {
//			for (cv::Point& element:ellipsecontour) {
//				ImageMaskCut.at<uchar>(element) = 0;
//			}
//		}
//
//
//
//
//		time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//		start = static_cast<double>(getTickCount());
//
//
//		//[6]整理结果，生成最终的mask图
//		Rect rect1 = cv::boundingRect(ImageMaskCut);
//		ImageMaskCut = ImageMaskCut(rect1).clone();
//		offsetMaskCut_x += rect1.x;
//		offsetMaskCut_y += rect1.y;
//		maskrect.x = offsetMaskCut_x;
//		maskrect.y = offsetMaskCut_y;
//		maskrect.width = ImageMaskCut.cols;
//		maskrect.height = ImageMaskCut.rows;
//		//
//		ROIx = this->maskrect.x;
//		ROIy = this->maskrect.y;
//		ROIwidth = this->ImageMaskCut.cols;
//		ROIheight = this->ImageMaskCut.rows;
//
//	}
//	return true;
//}



//SSE实现

bool  InsVision2DBase::CreateMaskCut(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	double x = ellipse.Center.x;
	double y = ellipse.Center.y;
	double radiusL = ellipse.RadiusL;
	double radiusS = ellipse.RadiusS;
	double angle = RAD2DEG(ellipse.angle);
	//
	if (1) {   //flag != 0

		double start, time1, time2, time3, time4;
		start = static_cast<double>(cv::getTickCount());

		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
		double Minx, Miny, Maxx, Maxy;
		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


		//[2024.01.09]计算roi的实际左上角点和右下角点
		double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
		InsLine linelefttemp(Minx, 0, PI / 2);
		InsLine linerighttemp(Maxx, 0, PI / 2);
		InsLine linebottomtemp(0, Miny, 0);
		InsLine linetoptemp(0, Maxy, 0);
		//
		double ellipseX, ellipseY;
		//
		double distanceleft = DistanceLineEllipse_ROI(linelefttemp,  ellipse,  ellipseX,  ellipseY);
		rect_x_start = ellipseX;
		double distanceright = DistanceLineEllipse_ROI(linerighttemp, ellipse,  ellipseX, ellipseY);
		rect_x_end = ellipseX;
		double distancebottom = DistanceLineEllipse_ROI(linebottomtemp, ellipse,  ellipseX, ellipseY);
		rect_y_start = ellipseY;
		double distancetop = DistanceLineEllipse_ROI(linetoptemp, ellipse,  ellipseX, ellipseY);
		rect_y_end = ellipseY;
		//
		int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
		int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
		int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
		//
		this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		this->offsetMaskCut_x = rectangle_x;
		this->offsetMaskCut_y = rectangle_y;
		//
		





		//[3]生成第一版mask图
		this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(offsetMaskCut_x, offsetMaskCut_y);

		if (rectangle_height == 0 || rectangle_width==0) {
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			ROIx = 0;
			ROIy = 0;
			ROIwidth = 0;
			ROIheight = 0;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}

		////testcode
		cv::ellipse(ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, cv::FILLED);

		//[4]绘制椭圆
		//获取所有临近边缘的点
		cv::ellipse(ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, 3, cv::LINE_8);

		time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());


		vector<cv::Point> ellipsecontour;
		//
		float cosangle = cos(ellipse.angle);
		float sinangle = sin(ellipse.angle);
		float centerx = ellipse.Center.x - 0.5 - offset.x;
		float centery = ellipse.Center.y - 0.5 - offset.y;
		float rl = ellipse.RadiusL;
		float rs = ellipse.RadiusS;
		__m128 rls = _mm_set1_ps(rl);
		__m128 rss = _mm_set1_ps(rs);
		float  x1, y1;
		//
		__m128i move_ellipsemask = _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, 3, -1, -1, -1);
		__m128 ones = _mm_set1_ps(1.0f);
		//
		int heightImageMaskCut = ImageMaskCut.rows;
		int widthImageMaskCut = ImageMaskCut.cols;



		//【sse实现】
		float* deltaxc = new float[widthImageMaskCut];
		float* _deltaxs = new float[widthImageMaskCut];
		for (int c = 0; c < widthImageMaskCut; c++) {
			deltaxc[c] = (c - centerx)*cosangle;
			_deltaxs[c] = -(c - centerx)*sinangle;
		}
		//
		float flags[4];
		//
		for (int r = 0; r < heightImageMaskCut; r++) {
			uchar* data = ImageMaskCut.ptr<uchar>(r);
			//
			float deltays = (r - centery) * sinangle;
			float deltayc = (r - centery)  * cosangle;
			//
			__m128 deltayss = _mm_set1_ps(deltays);
			__m128 deltaycs = _mm_set1_ps(deltayc);
			//
			int c = 0;
			for (; c < widthImageMaskCut - 15; c += 16) {
				//
				__m128i maskdata = _mm_loadu_si128((__m128i *)(data + c));
				if (_mm_testc_si128(_mm_adds_epi8(maskdata, one_128_8), one_128_8) == true) {
					//如果全为0，直接跳过
					continue;
				}
				for (int t = c; t < c + 16; t += 4) {
					//
					__m128 deltaxc_4f = _mm_load_ps(deltaxc + t);
					__m128 _deltaxs_4f = _mm_load_ps(_deltaxs + t);
					//
					__m128 x1 = _mm_div_ps(_mm_add_ps(deltaxc_4f, deltayss), rls);
					__m128 y1 = _mm_div_ps(_mm_add_ps(_deltaxs_4f, deltaycs), rss);
					__m128 flag__ = _mm_cmple_ps(_mm_add_ps(_mm_mul_ps(x1, x1), _mm_mul_ps(y1, y1)), ones);
					//
					_mm_storeu_ps(flags, flag__);
					for (int i = 0; i < 4; i++) {
						if (flags[i] < 0.5) {   //data [t + i] != 0 &&
							//ellipsecontour.emplace_back(t + i, r);
							data[t + i] = 0;
						}
					}
				}

			}

			for (; c < widthImageMaskCut; c++) {
				if (data[c] != 0) {
					x1 = (deltaxc[c] + deltays) / rl;
					y1 = (_deltaxs[c] + deltayc) / rs;
					//
					if (x1*x1 + y1 * y1 > 1.0) {
						//记录不在椭圆内部的点
						//ellipsecontour.emplace_back(c, r);
						data[c] = 0;
					}
				}
			}
		}
		delete[] deltaxc;
		delete[] _deltaxs;




		time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());




		//[6]整理结果，生成最终的mask图
		this->maskrect.x = this->offsetMaskCut_x;
		this->maskrect.y = this->offsetMaskCut_y;
		this->maskrect.width = this->ImageMaskCut.cols;
		this->maskrect.height = this->ImageMaskCut.rows;

		ROIx = this->maskrect.x;
		ROIy = this->maskrect.y;
		ROIwidth = this->ImageMaskCut.cols;
		ROIheight = this->ImageMaskCut.rows;


		time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());

	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}



bool  InsVision2DBase::CreateMaskCut_fast(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	double x = ellipse.Center.x;
	double y = ellipse.Center.y;
	double radiusL = ellipse.RadiusL;
	double radiusS = ellipse.RadiusS;
	double angle = RAD2DEG(ellipse.angle);
	//
	if (1) {   //flag != 0

		double start, time1, time2, time3, time4;
		start = static_cast<double>(cv::getTickCount());

		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
		double Minx, Miny, Maxx, Maxy;
		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


		//[2024.01.09]计算roi的实际左上角点和右下角点
		double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
		InsLine linelefttemp(Minx, 0, PI / 2);
		InsLine linerighttemp(Maxx, 0, PI / 2);
		InsLine linebottomtemp(0, Miny, 0);
		InsLine linetoptemp(0, Maxy, 0);
		//
		double ellipseX, ellipseY;
		//
		double distanceleft = DistanceLineEllipse_ROI(linelefttemp, ellipse, ellipseX, ellipseY);
		rect_x_start = ellipseX;
		double distanceright = DistanceLineEllipse_ROI(linerighttemp, ellipse, ellipseX, ellipseY);
		rect_x_end = ellipseX;
		double distancebottom = DistanceLineEllipse_ROI(linebottomtemp, ellipse, ellipseX, ellipseY);
		rect_y_start = ellipseY;
		double distancetop = DistanceLineEllipse_ROI(linetoptemp, ellipse, ellipseX, ellipseY);
		rect_y_end = ellipseY;
		//
		int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
		int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
		int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
		//
		this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		this->offsetMaskCut_x = rectangle_x;
		this->offsetMaskCut_y = rectangle_y;
		//



		//[3]生成第一版mask图
		this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(offsetMaskCut_x, offsetMaskCut_y);


		cv::ellipse(ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, cv::FILLED);



		//[6]整理结果，生成最终的mask图
		this->maskrect.x = this->offsetMaskCut_x;
		this->maskrect.y = this->offsetMaskCut_y;
		this->maskrect.width = this->ImageMaskCut.cols;
		this->maskrect.height = this->ImageMaskCut.rows;

		ROIx = this->maskrect.x;
		ROIy = this->maskrect.y;
		ROIwidth = this->ImageMaskCut.cols;
		ROIheight = this->ImageMaskCut.rows;


		time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());

	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}



bool  InsVision2DBase::CreateMaskCut_boundingbox(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	double x = ellipse.Center.x;
	double y = ellipse.Center.y;
	double radiusL = ellipse.RadiusL;
	double radiusS = ellipse.RadiusS;
	double angle = RAD2DEG(ellipse.angle);
	//
	if (1) {   //flag != 0


		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
		double Minx, Miny, Maxx, Maxy;
		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


		//[2024.01.09]计算roi的实际左上角点和右下角点
		double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
		InsLine linelefttemp(Minx, 0, PI / 2);
		InsLine linerighttemp(Maxx, 0, PI / 2);
		InsLine linebottomtemp(0, Miny, 0);
		InsLine linetoptemp(0, Maxy, 0);
		//
		double ellipseX, ellipseY;
		//
		double distanceleft = DistanceLineEllipse_ROI(linelefttemp, ellipse, ellipseX, ellipseY);
		rect_x_start = ellipseX;
		double distanceright = DistanceLineEllipse_ROI(linerighttemp, ellipse, ellipseX, ellipseY);
		rect_x_end = ellipseX;
		double distancebottom = DistanceLineEllipse_ROI(linebottomtemp, ellipse, ellipseX, ellipseY);
		rect_y_start = ellipseY;
		double distancetop = DistanceLineEllipse_ROI(linetoptemp, ellipse, ellipseX, ellipseY);
		rect_y_end = ellipseY;
		//
		int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
		int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
		int rectangle_width = min(max((int)round(rect_x_end), 0), width ) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height ) - rectangle_y;
		//
		this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		this->offsetMaskCut_x = rectangle_x;
		this->offsetMaskCut_y = rectangle_y;
		//



		//[3]生成第一版mask图
		this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);


		ROIx = this->maskrect.x;
		ROIy = this->maskrect.y;
		ROIwidth = rectangle_width;
		ROIheight = rectangle_height;

	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}











//稳定版本
//bool  InsVision2DBase::CreateMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
//	this->flagMask = 1;
//	//
//	if (polygon.points.size() == 0) {
//		//【防呆1】点数小于3个，需要做特殊处理
//		this->ImageMaskCut = Mat(0, 0, CV_8UC1, grayvalfront);
//		this->offsetMaskCut_x = 0;
//		this->offsetMaskCut_y = 0;
//		this->maskrect.x = 0;
//		this->maskrect.y = 0;
//		this->maskrect.width = 0;
//		this->maskrect.height = 0;
//		ROIx = 0;
//		ROIy = 0;
//		ROIwidth = 0;
//		ROIheight = 0;
//		return false;
//	}
//	else {
//		if (1) {   //flag!=0
//			start = static_cast<double>(getTickCount());
//
//
//
//			if (insmathobject.distancepointpoint(polygon.points.front(), polygon.points.back()) > Accurateness) {
//				polygon.points.push_back(polygon.points.front());
//			}
//
//
//			//1.计算亚像素的外接矩形左上右下点
//			double rect_x_start = polygon.points[0].x;
//			double rect_y_start = polygon.points[0].y;
//			double rect_x_end = polygon.points[0].x;
//			double rect_y_end = polygon.points[0].y;
//			for (int i = 0; i < polygon.points.size(); i++) {
//				if (polygon.points[i].x < rect_x_start) {
//					rect_x_start = polygon.points[i].x;
//				}
//				if (polygon.points[i].y < rect_y_start) {
//					rect_y_start = polygon.points[i].y;
//				}
//				if (polygon.points[i].x > rect_x_end) {
//					rect_x_end = polygon.points[i].x;
//				}
//				if (polygon.points[i].y > rect_y_end) {
//					rect_y_end = polygon.points[i].y;
//				}
//			}
//
//			
//
//			//【2023.12.28补丁：处理polygon输入的点共点或共线】
//			float rect_x_start_floor = floor(rect_x_start);
//			float rect_x_end_floor = floor(rect_x_end);
//			float rect_y_start_floor = floor(rect_y_start);
//			float rect_y_end_floor = floor(rect_y_end);
//			if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) > 0.5) {
//				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1); 
//				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//				int rectangle_width = 1;
//				if (rectangle_x>width-1) {
//					rectangle_width = 0;
//				}
//				int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
//				this->ImageMaskCut = Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
//				this->offsetMaskCut_x = rectangle_x;
//				this->offsetMaskCut_y = rectangle_y;
//				this->maskrect.x = rectangle_x;
//				this->maskrect.y = rectangle_y;
//				this->maskrect.width = this->ImageMaskCut.cols;
//				this->maskrect.height = this->ImageMaskCut.rows;
//				ROIx = this->maskrect.x;
//				ROIy = this->maskrect.y;
//				ROIwidth = this->ImageMaskCut.cols;
//				ROIheight = this->ImageMaskCut.rows;
//				return true;
//			}
//			else if (abs(rect_x_start_floor - rect_x_end_floor) > 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
//				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//				int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
//				int rectangle_height = 1;
//				if (rectangle_y > height - 1) {
//					rectangle_height = 0;
//				}
//				this->ImageMaskCut = Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
//				this->offsetMaskCut_x = rectangle_x;
//				this->offsetMaskCut_y = rectangle_y;
//				this->maskrect.x = rectangle_x;
//				this->maskrect.y = rectangle_y;
//				this->maskrect.width = this->ImageMaskCut.cols;
//				this->maskrect.height = this->ImageMaskCut.rows;
//				ROIx = this->maskrect.x;
//				ROIy = this->maskrect.y;
//				ROIwidth = this->ImageMaskCut.cols;
//				ROIheight = this->ImageMaskCut.rows;
//				return true;
//			}
//			else if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
//				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//				int rectangle_width = 1;
//				if (rectangle_x > width - 1) {
//					rectangle_width = 0;
//				}
//				int rectangle_height = 1;
//				if (rectangle_y > height - 1) {
//					rectangle_height = 0;
//				}
//				this->ImageMaskCut = Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
//				this->offsetMaskCut_x = rectangle_x;
//				this->offsetMaskCut_y = rectangle_y;
//				this->maskrect.x = rectangle_x;
//				this->maskrect.y = rectangle_y;
//				this->maskrect.width = this->ImageMaskCut.cols;
//				this->maskrect.height = this->ImageMaskCut.rows;
//				ROIx = this->maskrect.x;
//				ROIy = this->maskrect.y;
//				ROIwidth = this->ImageMaskCut.cols;
//				ROIheight = this->ImageMaskCut.rows;
//				return true;
//			}
//
//
//
//			//2.
//			int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//			int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//			int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
//			int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
//			//
//			this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
//			this->offsetMaskCut_x = rectangle_x;
//			this->offsetMaskCut_y = rectangle_y;
//			//
//			this->ImageMaskCut = Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
//			if (rectangle_width == 0 || rectangle_height == 0) {
//				this->offsetMaskCut_x = 0;
//				this->offsetMaskCut_y = 0;
//				this->maskrect.x = 0;
//				this->maskrect.y = 0;
//				this->maskrect.width = 0;
//				this->maskrect.height = 0;
//				ROIx = 0;
//				ROIy = 0;
//				ROIwidth = 0;
//				ROIheight = 0;
//				return false;
//			}
//
//			//2.处理越界polygon点
//			for (cv::Point2f& element : polygon.points) {
//				if (element.x<0) {
//					element.x = 0;
//				}
//				else if (element.x>=width) {
//					element.x = width;
//				}
//				if (element.y < 0) {
//					element.y = 0;
//				}
//				else if (element.y >= height) {
//					element.y = height;
//				}
//			}
//
//
//
//			//3.
//			std::vector<Point> pointsonsegment;
//			std::vector<Point> pointstest;
//			int numpointstemp = polygon.points.size() - 1;
//			for (int i = 0; i < numpointstemp; i++) {
//				//GetSegmentPoints_offset(pointsonsegment, polygon.points[i], polygon.points[i + 1], -this->offsetMaskCut_x, -this->offsetMaskCut_y)
//
//				GetSegmentPoints_offset_frontback(pointsonsegment, pointstest, polygon.points[i], polygon.points[i + 1] ,-this->offsetMaskCut_x, -this->offsetMaskCut_y);	
//			}
//
//
//			time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//
//			////【实现1】
//			//std::vector < std::vector<Point>> pointsonsegment0 = { pointsonsegment };
//			//drawContours(this->ImageMaskCut, pointsonsegment0, -1, 1, FILLED);
//
//			////【实现2】稳定版本
//		    cv::fillPoly(this->ImageMaskCut, pointsonsegment,1);
//
//			////【实现3】结果不对测试版本
//			//cv::fillPoly(this->ImageMaskCut, pointstest, 1);
//
//
//			time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//
//
//			//4.
//			//[1]
//			vector<int> flags;
//			if (polygon.points.size()<50) {
//				 flags = insmathobject.IfInPolygon_ROI(polygon, pointsonsegment, this->offsetMaskCut_x, this->offsetMaskCut_y, rectangle_width, rectangle_height);
//				 numpointstemp = pointsonsegment.size();
//				 for (int i = 0; i < numpointstemp; i++) {
//					 if (flags[i] == false) {
//						 this->ImageMaskCut.at<uchar>(pointsonsegment[i]) = 0;
//					 }
//				 }
//			}
//			
//
//
//			time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//
//
//			//
//
//
//			this->maskrect.x = this->offsetMaskCut_x;
//			this->maskrect.y = this->offsetMaskCut_y;
//			this->maskrect.width = this->ImageMaskCut.cols;
//			this->maskrect.height = this->ImageMaskCut.rows;
//
//			ROIx = this->maskrect.x;
//			ROIy = this->maskrect.y;
//			ROIwidth = this->ImageMaskCut.cols;
//			ROIheight = this->ImageMaskCut.rows;
//
//
//			time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//		}
//	}
//	return true;
//}




//bool  InsVision2DBase::CreateMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
//	this->flagMask = 1;
//	//
//	if (polygon.points.size() == 0) {
//		//【防呆1】点数小于3个，需要做特殊处理
//		this->ImageMaskCut = Mat(0, 0, CV_8UC1, grayvalfront);
//		this->offsetMaskCut_x = 0;
//		this->offsetMaskCut_y = 0;
//		this->maskrect.x = 0;
//		this->maskrect.y = 0;
//		this->maskrect.width = 0;
//		this->maskrect.height = 0;
//		ROIx = 0;
//		ROIy = 0;
//		ROIwidth = 0;
//		ROIheight = 0;
//		return false;
//	}
//	else {
//		if (1) {   //flag!=0
//			start = static_cast<double>(getTickCount());
//
//
//
//			if (insmathobject.distancepointpoint(polygon.points.front(), polygon.points.back()) > Accurateness) {
//				polygon.points.push_back(polygon.points.front());
//			}
//
//
//			//1.计算亚像素的外接矩形左上右下点
//			double rect_x_start = polygon.points[0].x;
//			double rect_y_start = polygon.points[0].y;
//			double rect_x_end = polygon.points[0].x;
//			double rect_y_end = polygon.points[0].y;
//			for (int i = 0; i < polygon.points.size(); i++) {
//				if (polygon.points[i].x < rect_x_start) {
//					rect_x_start = polygon.points[i].x;
//				}
//				if (polygon.points[i].y < rect_y_start) {
//					rect_y_start = polygon.points[i].y;
//				}
//				if (polygon.points[i].x > rect_x_end) {
//					rect_x_end = polygon.points[i].x;
//				}
//				if (polygon.points[i].y > rect_y_end) {
//					rect_y_end = polygon.points[i].y;
//				}
//			}
//
//
//
//			//【2023.12.28补丁：处理polygon输入的点共点或共线】
//			float rect_x_start_floor = floor(rect_x_start);
//			float rect_x_end_floor = floor(rect_x_end);
//			float rect_y_start_floor = floor(rect_y_start);
//			float rect_y_end_floor = floor(rect_y_end);
//			if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) > 0.5) {
//				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//				int rectangle_width = 1;
//				if (rectangle_x > width - 1) {
//					rectangle_width = 0;
//				}
//				int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
//				this->ImageMaskCut = Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
//				this->offsetMaskCut_x = rectangle_x;
//				this->offsetMaskCut_y = rectangle_y;
//				this->maskrect.x = rectangle_x;
//				this->maskrect.y = rectangle_y;
//				this->maskrect.width = this->ImageMaskCut.cols;
//				this->maskrect.height = this->ImageMaskCut.rows;
//				ROIx = this->maskrect.x;
//				ROIy = this->maskrect.y;
//				ROIwidth = this->ImageMaskCut.cols;
//				ROIheight = this->ImageMaskCut.rows;
//				return true;
//			}
//			else if (abs(rect_x_start_floor - rect_x_end_floor) > 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
//				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//				int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
//				int rectangle_height = 1;
//				if (rectangle_y > height - 1) {
//					rectangle_height = 0;
//				}
//				this->ImageMaskCut = Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
//				this->offsetMaskCut_x = rectangle_x;
//				this->offsetMaskCut_y = rectangle_y;
//				this->maskrect.x = rectangle_x;
//				this->maskrect.y = rectangle_y;
//				this->maskrect.width = this->ImageMaskCut.cols;
//				this->maskrect.height = this->ImageMaskCut.rows;
//				ROIx = this->maskrect.x;
//				ROIy = this->maskrect.y;
//				ROIwidth = this->ImageMaskCut.cols;
//				ROIheight = this->ImageMaskCut.rows;
//				return true;
//			}
//			else if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
//				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//				int rectangle_width = 1;
//				if (rectangle_x > width - 1) {
//					rectangle_width = 0;
//				}
//				int rectangle_height = 1;
//				if (rectangle_y > height - 1) {
//					rectangle_height = 0;
//				}
//				this->ImageMaskCut = Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
//				this->offsetMaskCut_x = rectangle_x;
//				this->offsetMaskCut_y = rectangle_y;
//				this->maskrect.x = rectangle_x;
//				this->maskrect.y = rectangle_y;
//				this->maskrect.width = this->ImageMaskCut.cols;
//				this->maskrect.height = this->ImageMaskCut.rows;
//				ROIx = this->maskrect.x;
//				ROIy = this->maskrect.y;
//				ROIwidth = this->ImageMaskCut.cols;
//				ROIheight = this->ImageMaskCut.rows;
//				return true;
//			}
//
//
//
//			//2.
//			int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
//			int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
//			int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
//			int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
//			//
//			this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
//			this->offsetMaskCut_x = rectangle_x;
//			this->offsetMaskCut_y = rectangle_y;
//			//
//			this->ImageMaskCut = Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
//			if (rectangle_width == 0 || rectangle_height == 0) {
//				this->offsetMaskCut_x = 0;
//				this->offsetMaskCut_y = 0;
//				this->maskrect.x = 0;
//				this->maskrect.y = 0;
//				this->maskrect.width = 0;
//				this->maskrect.height = 0;
//				ROIx = 0;
//				ROIy = 0;
//				ROIwidth = 0;
//				ROIheight = 0;
//				return false;
//			}
//
//			//2.处理越界polygon点
//			for (cv::Point2f& element : polygon.points) {
//				if (element.x < 0) {
//					element.x = 0;
//				}
//				else if (element.x >= width) {
//					element.x = width;
//				}
//				if (element.y < 0) {
//					element.y = 0;
//				}
//				else if (element.y >= height) {
//					element.y = height;
//				}
//			}
//
//
//
//			//3.
//			std::vector<Point> pointsonsegment;
//			std::vector<Point> pointstest;
//			int numpointstemp = polygon.points.size() - 1;
//			for (int i = 0; i < numpointstemp; i++) {
//				GetSegmentPoints_offset_frontback_morepoints(pointsonsegment, pointstest, polygon.points[i], polygon.points[i + 1], -this->offsetMaskCut_x, -this->offsetMaskCut_y);
//			}
//
//
//			time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//
//			////【实现1】
//			//std::vector < std::vector<Point>> pointsonsegment0 = { pointsonsegment };
//			//drawContours(this->ImageMaskCut, pointsonsegment0, -1, 1, FILLED);
//
//			////【实现2】稳定版本
//			//cv::fillPoly(this->ImageMaskCut, pointsonsegment, 1);
//
//			////【实现3】
//			cv::fillPoly(this->ImageMaskCut, pointstest, 1);
//
//
//
//			time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//
//
//			//4.
//			//[1]
//			vector<int> flags;
//			if (polygon.points.size() < 50) {
//				flags = insmathobject.IfInPolygon_ROI(polygon, pointsonsegment, this->offsetMaskCut_x, this->offsetMaskCut_y, rectangle_width, rectangle_height);
//				numpointstemp = pointsonsegment.size();
//				for (int i = 0; i < numpointstemp; i++) {
//					if (flags[i] == false) {
//						this->ImageMaskCut.at<uchar>(pointsonsegment[i]) = 0;
//					}
//					//else {
//					//	this->ImageMaskCut.at<uchar>(pointsonsegment[i]) = 1;
//					//}
//				}
//			}
//
//
//			time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//
//
//
//			//
//
//
//			this->maskrect.x = this->offsetMaskCut_x;
//			this->maskrect.y = this->offsetMaskCut_y;
//			this->maskrect.width = this->ImageMaskCut.cols;
//			this->maskrect.height = this->ImageMaskCut.rows;
//
//			ROIx = this->maskrect.x;
//			ROIy = this->maskrect.y;
//			ROIwidth = this->ImageMaskCut.cols;
//			ROIheight = this->ImageMaskCut.rows;
//
//
//			time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//			start = static_cast<double>(getTickCount());
//		}
//	}
//	return true;
//}






bool  InsVision2DBase::CreateMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	if (polygon.points.size() == 0) {
		//【防呆1】点数小于3个，需要做特殊处理
		this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = 0;
		this->maskrect.height = 0;
		ROIx = 0;
		ROIy = 0;
		ROIwidth = 0;
		ROIheight = 0;
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	else {
		if (1) {   //flag!=0
			start = static_cast<double>(cv::getTickCount());



			if (insmathobject.distancepointpoint(polygon.points.front(), polygon.points.back()) > Accurateness) {
				polygon.points.push_back(polygon.points.front());
			}


			//1.计算亚像素的外接矩形左上右下点
			double rect_x_start = polygon.points[0].x;
			double rect_y_start = polygon.points[0].y;
			double rect_x_end = polygon.points[0].x;
			double rect_y_end = polygon.points[0].y;
			for (int i = 0; i < polygon.points.size(); i++) {
				if (polygon.points[i].x < rect_x_start) {
					rect_x_start = polygon.points[i].x;
				}
				if (polygon.points[i].y < rect_y_start) {
					rect_y_start = polygon.points[i].y;
				}
				if (polygon.points[i].x > rect_x_end) {
					rect_x_end = polygon.points[i].x;
				}
				if (polygon.points[i].y > rect_y_end) {
					rect_y_end = polygon.points[i].y;
				}
			}



			//【2023.12.28补丁：处理polygon输入的点共点或共线】
			float rect_x_start_floor = floor(rect_x_start);
			float rect_x_end_floor = floor(rect_x_end);
			float rect_y_start_floor = floor(rect_y_start);
			float rect_y_end_floor = floor(rect_y_end);
			if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) > 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = 1;
				if (rectangle_x > width - 1) {
					rectangle_width = 0;
				}
				int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;
				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;
				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) > 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}
				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;
				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;
				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = 1;
				if (rectangle_x > width - 1) {
					rectangle_width = 0;
				}
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}
				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;
				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;
				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}



			//2.20250427
			//int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
			//int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
			//int rectangle_width = min(max((int)round(rect_x_end), 0), width-1) - rectangle_x;
			//int rectangle_height = min(max((int)round(rect_y_end), 0), height-1) - rectangle_y;
			int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
			int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
			int rectangle_width = min(max((int)round(rect_x_end), 0), width ) - rectangle_x;
			int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
			//
			this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
			this->offsetMaskCut_x = rectangle_x;
			this->offsetMaskCut_y = rectangle_y;
			//
			this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
			if (rectangle_width == 0 || rectangle_height == 0) {
				this->offsetMaskCut_x = 0;
				this->offsetMaskCut_y = 0;
				this->maskrect.x = 0;
				this->maskrect.y = 0;
				this->maskrect.width = 0;
				this->maskrect.height = 0;
				ROIx = 0;
				ROIy = 0;
				ROIwidth = 0;
				ROIheight = 0;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}

			////2.处理越界polygon点
			//for (cv::Point2f& element : polygon.points) {
			//	if (element.x < 0) {
			//		element.x = 0;
			//	}
			//	else if (element.x >= width) {
			//		element.x = width;
			//	}
			//	if (element.y < 0) {
			//		element.y = 0;
			//	}
			//	else if (element.y >= height) {
			//		element.y = height;
			//	}
			//}



			//3.
			std::vector<cv::Point> pointsonsegment;
			std::vector<cv::Point> pointstest;
			int numpointstemp = polygon.points.size() - 1;
			for (int i = 0; i < numpointstemp; i++) {
				GetSegmentPoints_offset_frontback_morepoints(pointsonsegment, pointstest, polygon.points[i], polygon.points[i + 1], -this->offsetMaskCut_x, -this->offsetMaskCut_y);
			}


			time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());

			////【实现1】
			//std::vector < std::vector<Point>> pointsonsegment0 = { pointsonsegment };
			//drawContours(this->ImageMaskCut, pointsonsegment0, -1, 1, FILLED);

			////【实现2】稳定版本
			//cv::fillPoly(this->ImageMaskCut, pointsonsegment, 1);

			////【实现3】
			cv::fillPoly(this->ImageMaskCut, pointstest, 1);



			time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());


			//4.
			//[1]
			vector<int> flags;
			if (polygon.points.size() < 50) {
				flags = insmathobject.IfInPolygon_ROI(polygon, pointsonsegment, this->offsetMaskCut_x, this->offsetMaskCut_y, rectangle_width, rectangle_height);
				numpointstemp = pointsonsegment.size();
				for (int i = 0; i < numpointstemp; i++) {
					if (flags[i] == false) {
						this->ImageMaskCut.at<uchar>(pointsonsegment[i]) = 0;
					}
					//else {
					//	this->ImageMaskCut.at<uchar>(pointsonsegment[i]) = 1;
					//}
				}
			}


			time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());



			//


			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = this->ImageMaskCut.cols;
			this->maskrect.height = this->ImageMaskCut.rows;

			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->ImageMaskCut.cols;
			ROIheight = this->ImageMaskCut.rows;


			time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());
		}
	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}





bool  InsVision2DBase::CreateMaskCut_fast(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	if (polygon.points.size() == 0) {
		//【防呆1】点数小于3个，需要做特殊处理
		this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = 0;
		this->maskrect.height = 0;
		ROIx = 0;
		ROIy = 0;
		ROIwidth = 0;
		ROIheight = 0;
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	else {
		if (1) {   //flag!=0
			start = static_cast<double>(cv::getTickCount());



			if (insmathobject.distancepointpoint(polygon.points.front(), polygon.points.back()) > Accurateness) {
				polygon.points.push_back(polygon.points.front());
			}


			//1.计算亚像素的外接矩形左上右下点
			double rect_x_start = polygon.points[0].x;
			double rect_y_start = polygon.points[0].y;
			double rect_x_end = polygon.points[0].x;
			double rect_y_end = polygon.points[0].y;
			for (int i = 0; i < polygon.points.size(); i++) {
				if (polygon.points[i].x < rect_x_start) {
					rect_x_start = polygon.points[i].x;
				}
				if (polygon.points[i].y < rect_y_start) {
					rect_y_start = polygon.points[i].y;
				}
				if (polygon.points[i].x > rect_x_end) {
					rect_x_end = polygon.points[i].x;
				}
				if (polygon.points[i].y > rect_y_end) {
					rect_y_end = polygon.points[i].y;
				}
			}



			//【2023.12.28补丁：处理polygon输入的点共点或共线】
			float rect_x_start_floor = floor(rect_x_start);
			float rect_x_end_floor = floor(rect_x_end);
			float rect_y_start_floor = floor(rect_y_start);
			float rect_y_end_floor = floor(rect_y_end);
			if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) > 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = 1;
				if (rectangle_x > width - 1) {
					rectangle_width = 0;
				}
				int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;
				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;
				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) > 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}
				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;
				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;
				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = 1;
				if (rectangle_x > width - 1) {
					rectangle_width = 0;
				}
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}
				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;
				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;
				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}



			//2.
			int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
			int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
			int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
			int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
			//
			this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
			this->offsetMaskCut_x = rectangle_x;
			this->offsetMaskCut_y = rectangle_y;
			//
			this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
			if (rectangle_width == 0 || rectangle_height == 0) {
				this->offsetMaskCut_x = 0;
				this->offsetMaskCut_y = 0;
				this->maskrect.x = 0;
				this->maskrect.y = 0;
				this->maskrect.width = 0;
				this->maskrect.height = 0;
				ROIx = 0;
				ROIy = 0;
				ROIwidth = 0;
				ROIheight = 0;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}



			////3.
			//std::vector<Point> pointsonsegment;
			//std::vector<Point> pointstest;
			//int numpointstemp = polygon.points.size() - 1;
			//for (int i = 0; i < numpointstemp; i++) {
			//	GetSegmentPoints_offset_frontback_morepoints(pointsonsegment, pointstest, polygon.points[i], polygon.points[i + 1], -this->offsetMaskCut_x, -this->offsetMaskCut_y);
			//}
			//time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
			//start = static_cast<double>(getTickCount());
			//cv::fillPoly(this->ImageMaskCut, pointstest, 1);

			vector<cv::Point> ppp;
			for (int k = 0; k < polygon.points.size();k++) {
				ppp.emplace_back(round(polygon.points[k].x - this->offsetMaskCut_x), round(polygon.points[k].y - this->offsetMaskCut_y));
			}
			cv::fillPoly(this->ImageMaskCut, ppp, 1);


			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = this->ImageMaskCut.cols;
			this->maskrect.height = this->ImageMaskCut.rows;

			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->ImageMaskCut.cols;
			ROIheight = this->ImageMaskCut.rows;


			time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());
		}
	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}







bool  InsVision2DBase::CreateMaskCut_boundingbox(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	if (polygon.points.size() == 0) {
		//【防呆1】点数小于3个，需要做特殊处理
		this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = 0;
		this->maskrect.height = 0;
		ROIx = 0;
		ROIy = 0;
		ROIwidth = 0;
		ROIheight = 0;
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	else {
		if (1) {   //flag!=0

			if (insmathobject.distancepointpoint(polygon.points.front(), polygon.points.back()) > Accurateness) {
				polygon.points.push_back(polygon.points.front());
			}


			//1.计算亚像素的外接矩形左上右下点
			double rect_x_start = polygon.points[0].x;
			double rect_y_start = polygon.points[0].y;
			double rect_x_end = polygon.points[0].x;
			double rect_y_end = polygon.points[0].y;
			for (int i = 0; i < polygon.points.size(); i++) {
				if (polygon.points[i].x < rect_x_start) {
					rect_x_start = polygon.points[i].x;
				}
				if (polygon.points[i].y < rect_y_start) {
					rect_y_start = polygon.points[i].y;
				}
				if (polygon.points[i].x > rect_x_end) {
					rect_x_end = polygon.points[i].x;
				}
				if (polygon.points[i].y > rect_y_end) {
					rect_y_end = polygon.points[i].y;
				}
			}



			////【2023.12.28补丁：处理polygon输入的点共点或共线】
			float rect_x_start_floor = floor(rect_x_start);
			float rect_x_end_floor = floor(rect_x_end);
			float rect_y_start_floor = floor(rect_y_start);
			float rect_y_end_floor = floor(rect_y_end);

			if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) > 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = 1;
				if (rectangle_x > width - 1) {
					rectangle_width = 0;
				}
				int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;

				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);

				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;

				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;

				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) > 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}

				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);

				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;

				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;

				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) < 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = 1;
				if (rectangle_x > width - 1) {
					rectangle_width = 0;
				}
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}

				this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);

				this->offsetMaskCut_x = rectangle_x;
				this->offsetMaskCut_y = rectangle_y;

				this->maskrect.x = rectangle_x;
				this->maskrect.y = rectangle_y;
				this->maskrect.width = this->ImageMaskCut.cols;
				this->maskrect.height = this->ImageMaskCut.rows;

				ROIx = this->maskrect.x;
				ROIy = this->maskrect.y;
				ROIwidth = this->ImageMaskCut.cols;
				ROIheight = this->ImageMaskCut.rows;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}



			//2.
			int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
			int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
			int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
			int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
			//
			this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
			this->offsetMaskCut_x = rectangle_x;
			this->offsetMaskCut_y = rectangle_y;
			//
			this->ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
			if (rectangle_width == 0 || rectangle_height == 0) {
				this->offsetMaskCut_x = 0;
				this->offsetMaskCut_y = 0;
				this->maskrect.x = 0;
				this->maskrect.y = 0;
				this->maskrect.width = 0;
				this->maskrect.height = 0;
				ROIx = 0;
				ROIy = 0;
				ROIwidth = 0;
				ROIheight = 0;
				if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					return true;
				}
			}



			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = rectangle_width;
			ROIheight = rectangle_height;

		}
	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}








bool  InsVision2DBase::CreateMaskCut(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	if (ellipsalarc.radiusl < 0 || ellipsalarc.radiuss < 0 || ellipsalarc.radiusspan < 0 || abs(ellipsalarc.radiusspan - 1) < Accurateness) {
		this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = 0;
		this->maskrect.height = 0;
		ROIx = 0;
		ROIy = 0;
		ROIwidth = 0;
		ROIheight = 0;
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	//
	double x = ellipsalarc.x;
	double y = ellipsalarc.y;
	double radiusinsidel, radiusoutsidel;
	double radiusinsides, radiusoutsides;
	if (ellipsalarc.radiusspan > 1) {
		radiusoutsidel = ellipsalarc.radiusl*ellipsalarc.radiusspan;
		radiusinsidel = ellipsalarc.radiusl;
		//
		radiusoutsides = ellipsalarc.radiuss*ellipsalarc.radiusspan;
		radiusinsides = ellipsalarc.radiuss;
	}
	else {
		radiusoutsidel = ellipsalarc.radiusl;
		radiusinsidel = ellipsalarc.radiusl*ellipsalarc.radiusspan;
		//
		radiusoutsides = ellipsalarc.radiuss;
		radiusinsides = ellipsalarc.radiuss*ellipsalarc.radiusspan;
	}
	double anglestart = RAD2DEG(ellipsalarc.angleStart);
	double angleSpan = RAD2DEG(ellipsalarc.angleSpan);
	if (abs(angleSpan)<1 && abs(angleSpan)>0.01) {
		if (angleSpan>0) {
			angleSpan = 1;
		}
		else {
			angleSpan = -1;
		}
	}
	double angleend = anglestart+ angleSpan;
	//
	if (1) {   //flag != 0

		double start, time1, time2, time3, time4;
		start = static_cast<double>(cv::getTickCount());

		InsEllipse ellipse(x,y, radiusoutsidel, radiusoutsides, ellipsalarc.angle);


		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
		double Minx, Miny, Maxx, Maxy;
		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


		//[2024.01.09]计算roi的实际左上角点和右下角点
		double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
		InsLine linelefttemp(Minx, 0, PI / 2);
		InsLine linerighttemp(Maxx, 0, PI / 2);
		InsLine linebottomtemp(0, Miny, 0);
		InsLine linetoptemp(0, Maxy, 0);
		//
		double ellipseX, ellipseY;
		//
		double distanceleft = DistanceLineEllipse_ROI(linelefttemp, ellipse, ellipseX, ellipseY);
		rect_x_start = ellipseX;
		double distanceright = DistanceLineEllipse_ROI(linerighttemp, ellipse, ellipseX, ellipseY);
		rect_x_end = ellipseX;
		double distancebottom = DistanceLineEllipse_ROI(linebottomtemp, ellipse, ellipseX, ellipseY);
		rect_y_start = ellipseY;
		double distancetop = DistanceLineEllipse_ROI(linetoptemp, ellipse, ellipseX, ellipseY);
		rect_y_end = ellipseY;
		//
		int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
		int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
		int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
		//
		this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		this->offsetMaskCut_x = rectangle_x;
		this->offsetMaskCut_y = rectangle_y;
		//
		//


		//[3]生成第一版mask图
		this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(offsetMaskCut_x, offsetMaskCut_y);



		//[1]原始版本
		cv::ellipse(this->ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusoutsidel, radiusoutsides),
			RAD2DEG(ellipsalarc.angle), anglestart, angleend, 1, cv::FILLED, cv::LINE_8);
		cv::ellipse(this->ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusinsidel, radiusinsides),
			RAD2DEG(ellipsalarc.angle),0, 360, 0, cv::FILLED, cv::LINE_8);

		//[2]新版本
		//vector<cv::Point> pointsellipsecontour;
		//ellipse2Polyzy_rad(Point2d(x, y) - offset, Size2d(radiusoutsidel, radiusoutsides), ellipsalarc.angle,DEG2RAD( anglestart)
		//	, DEG2RAD(angleend), 0.005, pointsellipsecontour);
		//cv::fillPoly(this->ImageMaskCut, pointsellipsecontour, 1, 8);
		//cv::ellipse(this->ImageMaskCut, Point2d(x, y) - offset, Size(radiusinsidel, radiusinsides),
		//	RAD2DEG(ellipsalarc.angle), 0, 360, 0, FILLED, LINE_8);




		//[6]整理结果，生成最终的mask图
		cv::Rect recttemp = boundingRect(this->ImageMaskCut);
		this->ImageMaskCut = this->ImageMaskCut(recttemp).clone();

		this->offsetMaskCut_x += recttemp.x;
		this->offsetMaskCut_y += recttemp.y;

		this->maskrect.x = this->offsetMaskCut_x;
		this->maskrect.y = this->offsetMaskCut_y;
		this->maskrect.width = this->ImageMaskCut.cols;
		this->maskrect.height = this->ImageMaskCut.rows;

		ROIx = this->maskrect.x;
		ROIy = this->maskrect.y;
		ROIwidth = this->ImageMaskCut.cols;
		ROIheight = this->ImageMaskCut.rows;


		time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());

	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}






bool  InsVision2DBase::CreateMaskCut_fast(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	if (ellipsalarc.radiusl < 0 || ellipsalarc.radiuss < 0 || ellipsalarc.radiusspan < 0 || abs(ellipsalarc.radiusspan - 1) < Accurateness) {
		this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = 0;
		this->maskrect.height = 0;
		ROIx = 0;
		ROIy = 0;
		ROIwidth = 0;
		ROIheight = 0;
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	//
	double x = ellipsalarc.x;
	double y = ellipsalarc.y;
	double radiusinsidel, radiusoutsidel;
	double radiusinsides, radiusoutsides;
	if (ellipsalarc.radiusspan > 1) {
		radiusoutsidel = ellipsalarc.radiusl*ellipsalarc.radiusspan;
		radiusinsidel = ellipsalarc.radiusl;
		//
		radiusoutsides = ellipsalarc.radiuss*ellipsalarc.radiusspan;
		radiusinsides = ellipsalarc.radiuss;
	}
	else {
		radiusoutsidel = ellipsalarc.radiusl;
		radiusinsidel = ellipsalarc.radiusl*ellipsalarc.radiusspan;
		//
		radiusoutsides = ellipsalarc.radiuss;
		radiusinsides = ellipsalarc.radiuss*ellipsalarc.radiusspan;
	}
	double anglestart = RAD2DEG(ellipsalarc.angleStart);
	double angleSpan = RAD2DEG(ellipsalarc.angleSpan);
	if (abs(angleSpan) < 1 && abs(angleSpan) > 0.01) {
		if (angleSpan > 0) {
			angleSpan = 1;
		}
		else {
			angleSpan = -1;
		}
	}
	double angleend = anglestart + angleSpan;
	//
	if (1) {   //flag != 0

		double start, time1, time2, time3, time4;
		start = static_cast<double>(cv::getTickCount());

		InsEllipse ellipse(x, y, radiusoutsidel, radiusoutsides, ellipsalarc.angle);


		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
		double Minx, Miny, Maxx, Maxy;
		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


		//[2024.01.09]计算roi的实际左上角点和右下角点
		double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
		InsLine linelefttemp(Minx, 0, PI / 2);
		InsLine linerighttemp(Maxx, 0, PI / 2);
		InsLine linebottomtemp(0, Miny, 0);
		InsLine linetoptemp(0, Maxy, 0);
		//
		double ellipseX, ellipseY;
		//
		double distanceleft = DistanceLineEllipse_ROI(linelefttemp, ellipse, ellipseX, ellipseY);
		rect_x_start = ellipseX;
		double distanceright = DistanceLineEllipse_ROI(linerighttemp, ellipse, ellipseX, ellipseY);
		rect_x_end = ellipseX;
		double distancebottom = DistanceLineEllipse_ROI(linebottomtemp, ellipse, ellipseX, ellipseY);
		rect_y_start = ellipseY;
		double distancetop = DistanceLineEllipse_ROI(linetoptemp, ellipse, ellipseX, ellipseY);
		rect_y_end = ellipseY;
		//
		int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
		int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
		int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
		//
		this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		this->offsetMaskCut_x = rectangle_x;
		this->offsetMaskCut_y = rectangle_y;
		//
		//


		//[3]生成第一版mask图
		this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(offsetMaskCut_x, offsetMaskCut_y);



		//[1]原始版本
		cv::ellipse(this->ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusoutsidel, radiusoutsides),
			RAD2DEG(ellipsalarc.angle), anglestart, angleend, 1, cv::FILLED, cv::LINE_8);
		cv::ellipse(this->ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusinsidel, radiusinsides),
			RAD2DEG(ellipsalarc.angle), 0, 360, 0, cv::FILLED, cv::LINE_8);

		//[2]新版本
		//vector<cv::Point> pointsellipsecontour;
		//ellipse2Polyzy_rad(Point2d(x, y) - offset, Size2d(radiusoutsidel, radiusoutsides), ellipsalarc.angle,DEG2RAD( anglestart)
		//	, DEG2RAD(angleend), 0.005, pointsellipsecontour);
		//cv::fillPoly(this->ImageMaskCut, pointsellipsecontour, 1, 8);
		//cv::ellipse(this->ImageMaskCut, Point2d(x, y) - offset, Size(radiusinsidel, radiusinsides),
		//	RAD2DEG(ellipsalarc.angle), 0, 360, 0, FILLED, LINE_8);




		//[6]整理结果，生成最终的mask图
		cv::Rect recttemp = boundingRect(this->ImageMaskCut);
		this->ImageMaskCut = this->ImageMaskCut(recttemp).clone();

		this->offsetMaskCut_x += recttemp.x;
		this->offsetMaskCut_y += recttemp.y;

		this->maskrect.x = this->offsetMaskCut_x;
		this->maskrect.y = this->offsetMaskCut_y;
		this->maskrect.width = this->ImageMaskCut.cols;
		this->maskrect.height = this->ImageMaskCut.rows;

		ROIx = this->maskrect.x;
		ROIy = this->maskrect.y;
		ROIwidth = this->ImageMaskCut.cols;
		ROIheight = this->ImageMaskCut.rows;


		time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());

	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}





bool  InsVision2DBase::CreateMaskCut_boundingbox(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	if (ellipsalarc.radiusl < 0 || ellipsalarc.radiuss < 0 || ellipsalarc.radiusspan < 0 || abs(ellipsalarc.radiusspan - 1) < Accurateness) {
		this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		this->offsetMaskCut_x = 0;
		this->offsetMaskCut_y = 0;
		this->maskrect.x = 0;
		this->maskrect.y = 0;
		this->maskrect.width = 0;
		this->maskrect.height = 0;
		ROIx = 0;
		ROIy = 0;
		ROIwidth = 0;
		ROIheight = 0;
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	//
	double x = ellipsalarc.x;
	double y = ellipsalarc.y;
	double radiusinsidel, radiusoutsidel;
	double radiusinsides, radiusoutsides;
	if (ellipsalarc.radiusspan > 1) {
		radiusoutsidel = ellipsalarc.radiusl*ellipsalarc.radiusspan;
		radiusinsidel = ellipsalarc.radiusl;
		//
		radiusoutsides = ellipsalarc.radiuss*ellipsalarc.radiusspan;
		radiusinsides = ellipsalarc.radiuss;
	}
	else {
		radiusoutsidel = ellipsalarc.radiusl;
		radiusinsidel = ellipsalarc.radiusl*ellipsalarc.radiusspan;
		//
		radiusoutsides = ellipsalarc.radiuss;
		radiusinsides = ellipsalarc.radiuss*ellipsalarc.radiusspan;
	}
	double anglestart = RAD2DEG(ellipsalarc.angleStart);
	double angleSpan = RAD2DEG(ellipsalarc.angleSpan);
	if (abs(angleSpan) < 1 && abs(angleSpan) > 0.01) {
		if (angleSpan > 0) {
			angleSpan = 1;
		}
		else {
			angleSpan = -1;
		}
	}
	double angleend = anglestart + angleSpan;
	//
	if (1) {   //flag != 0

		double start, time1, time2, time3, time4;
		start = static_cast<double>(cv::getTickCount());

		InsEllipse ellipse(x, y, radiusoutsidel, radiusoutsides, ellipsalarc.angle);


		vector<cv::Point2f> pointsellipse = points_RotatedRect(cv::RotatedRect(ellipse.Center, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)));
		double Minx, Miny, Maxx, Maxy;
		Miny = CountMin({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Minx = CountMin({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });
		Maxy = CountMax({ pointsellipse[0].y,pointsellipse[1].y, pointsellipse[2].y, pointsellipse[3].y });
		Maxx = CountMax({ pointsellipse[0].x,pointsellipse[1].x, pointsellipse[2].x, pointsellipse[3].x });


		//[2024.01.09]计算roi的实际左上角点和右下角点
		double rect_x_start, rect_y_start, rect_x_end, rect_y_end;
		InsLine linelefttemp(Minx, 0, PI / 2);
		InsLine linerighttemp(Maxx, 0, PI / 2);
		InsLine linebottomtemp(0, Miny, 0);
		InsLine linetoptemp(0, Maxy, 0);
		//
		double ellipseX, ellipseY;
		//
		double distanceleft = DistanceLineEllipse_ROI(linelefttemp, ellipse, ellipseX, ellipseY);
		rect_x_start = ellipseX;
		double distanceright = DistanceLineEllipse_ROI(linerighttemp, ellipse, ellipseX, ellipseY);
		rect_x_end = ellipseX;
		double distancebottom = DistanceLineEllipse_ROI(linebottomtemp, ellipse, ellipseX, ellipseY);
		rect_y_start = ellipseY;
		double distancetop = DistanceLineEllipse_ROI(linetoptemp, ellipse, ellipseX, ellipseY);
		rect_y_end = ellipseY;
		//
		int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
		int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
		int rectangle_width = min(max((int)round(rect_x_end), 0), width) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height) - rectangle_y;
		//
		this->maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		this->offsetMaskCut_x = rectangle_x;
		this->offsetMaskCut_y = rectangle_y;
		//
		//


		//[3]生成第一版mask图
		this->ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(offsetMaskCut_x, offsetMaskCut_y);



		//[1]原始版本
		cv::ellipse(this->ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusoutsidel, radiusoutsides),
			RAD2DEG(ellipsalarc.angle), anglestart , angleend , 1, cv::FILLED, cv::LINE_8);
		cv::ellipse(this->ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusinsidel, radiusinsides),
			RAD2DEG(ellipsalarc.angle),0, 360, 0, cv::FILLED, cv::LINE_8);

		////[2]新版本
		//vector<cv::Point> pointsellipsecontour;
		//ellipse2Polyzy_rad(Point2d(x, y) - offset, Size2d(radiusoutsidel, radiusoutsides), ellipsalarc.angle, DEG2RAD(anglestart)
		//	, DEG2RAD(angleend), 0.005, pointsellipsecontour);
		//cv::fillPoly(this->ImageMaskCut, pointsellipsecontour, 1, 8);
		//cv::ellipse(this->ImageMaskCut, Point2d(x, y) - offset, Size(radiusinsidel, radiusinsides),
		//	RAD2DEG(ellipsalarc.angle), 0, 360, 0, FILLED, LINE_8);







		//[6]整理结果，生成最终的mask图
		cv::Rect recttemp = boundingRect(this->ImageMaskCut);
		this->ImageMaskCut = cv::Mat::ones(recttemp.height, recttemp.width, CV_8UC1);

		this->offsetMaskCut_x += recttemp.x;
		this->offsetMaskCut_y += recttemp.y;

		this->maskrect.x = this->offsetMaskCut_x;
		this->maskrect.y = this->offsetMaskCut_y;
		this->maskrect.width = this->ImageMaskCut.cols;
		this->maskrect.height = this->ImageMaskCut.rows;

		ROIx = this->maskrect.x;
		ROIy = this->maskrect.y;
		ROIwidth = this->ImageMaskCut.cols;
		ROIheight = this->ImageMaskCut.rows;


		time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());

	}
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}







bool  InsVision2DBase::CreateMaskCut(InsRectangle rectangle, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	int rectangle_x = max(min(int(round(rectangle.x)), width-1),0);
	int rectangle_y = max(min(int(round(rectangle.y)), height - 1), 0);
	int rectangle_width = max(min(int(round(rectangle.x+rectangle.width)), width ), 0) - rectangle_x;
	int rectangle_height = max(min(int(round(rectangle.y + rectangle.height)), height), 0) - rectangle_y;
	//
	if (1) {    //flag != 0
		int height1 = min(rectangle_height, height - rectangle_y);
		int width1 = min(rectangle_width, width - rectangle_x);
		ImageMaskCut = cv::Mat(height1, width1, CV_8UC1, 1);
		//截取mask图像至小图
		if (height1 < 1 || width1 < 1) {
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1, 1);
		}
		else {
			this->offsetMaskCut_x = rectangle_x;
			this->offsetMaskCut_y = rectangle_y;
			this->maskrect.x = rectangle_x;
			this->maskrect.y = rectangle_y;
			this->maskrect.width = width1;
			this->maskrect.height = height1;
		}
	}
	ROIx = this->maskrect.x;
	ROIy = this->maskrect.y;
	ROIwidth = this->maskrect.width;
	ROIheight = this->maskrect.height;
	//
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}







bool  InsVision2DBase::CreateMaskCut_fast(InsRectangle rectangle, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	this->flagMask = 1;
	//
	int rectangle_x = round(rectangle.x);
	int rectangle_y = round(rectangle.y);
	int rectangle_width = round(rectangle.x + rectangle.width) - rectangle_x;
	int rectangle_height = round(rectangle.y + rectangle.height) - rectangle_y;
	//
	if (1) {    //flag != 0
		int height1 = min(rectangle_height, height - rectangle_y);
		int width1 = min(rectangle_width, width - rectangle_x);
		ImageMaskCut = cv::Mat(height1, width1, CV_8UC1, 1);
		//截取mask图像至小图
		if (height1 < 1 || width1 < 1) {
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
		}
		else {
			this->offsetMaskCut_x = rectangle_x;
			this->offsetMaskCut_y = rectangle_y;
			this->maskrect.x = rectangle_x;
			this->maskrect.y = rectangle_y;
			this->maskrect.width = width1;
			this->maskrect.height = height1;
		}
	}
	ROIx = this->maskrect.x;
	ROIy = this->maskrect.y;
	ROIwidth = this->maskrect.width;
	ROIheight = this->maskrect.height;
	//
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}





bool InsVision2DBase::CreateMaskCut(double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight){
	this->flagMask = 0;
	//
	ImageMaskCut = cv::Mat(0,0,CV_8UC1);
	this->offsetMaskCut_x = 0;
	this->offsetMaskCut_y = 0;
	this->maskrect.x = 0;
	this->maskrect.y = 0;
	this->maskrect.width = 0;
	this->maskrect.height = 0;
	//
	ROIx = 0;
	ROIy = 0;
	ROIwidth = 0;
	ROIheight = 0;
	return true;
}






bool InsVision2DBase::SetMaskImage(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
    //【情况1】输入MaskImage格式(通道、尺寸)有问题直接退出
	if (MaskImage.channels != 1 || MaskImage.width != InputImageWidth || MaskImage.height!= InputImageHeight) {
		return false;
	}
	if (this->flagMask == 1) {
		//【情况2】之前绘制了ROI，计算ROI和MaskImage的交集覆盖原Mask图
		cv::Mat mask(MaskImage.height, MaskImage.width, CV_8UC1, MaskImage.data, MaskImage.stride);
		cv::Rect rectmask_input = cv::boundingRect(mask);
		//
		int newx = max(int(this->maskrect.x), rectmask_input.x);
		int newy = max(int(this->maskrect.y), rectmask_input.y);
		int newwidth = min(int(this->maskrect.x + this->maskrect.width), int(rectmask_input.x+ rectmask_input.width)) - newx;
		int newheight = min(int(this->maskrect.y + this->maskrect.height), int(rectmask_input.y + rectmask_input.height)) - newy;
		//
		if (newwidth <=0 || newheight <=0) {
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1);
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
		else {
			cv::Mat temp = this->ImageMaskCut.clone();
			this->ImageMaskCut.setTo(0);
			for (int r = newy; r < newy+newheight; r++) {
				uchar* data_temp = temp.ptr<uchar>(r - this->maskrect.y);
				uchar* data_roi = this->ImageMaskCut.ptr<uchar>(r- this->maskrect.y);
				uchar* data_mask = mask.ptr<uchar>(r);
				for (int c = newx; c < newx+newwidth; c++) {
					if (data_mask[c] != 0 && data_temp[c - int(this->maskrect.x)]!=0) {
						data_roi[c - int(this->maskrect.x)] = 1;
					}
				}
			}
			//
			cv::Rect r = boundingRect(this->ImageMaskCut);
			this->ImageMaskCut = this->ImageMaskCut(r).clone();
			this->offsetMaskCut_x += r.x;
			this->offsetMaskCut_y += r.y;
			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = r.width;
			this->maskrect.height = r.height;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
	}
	else {
		//【情况4】之前为无ROI模式
		this->flagMask = 1;
		//
		cv::Mat mask(MaskImage.height, MaskImage.width, CV_8UC1, MaskImage.data, MaskImage.stride);
		cv::Rect rectmask_input = cv::boundingRect(mask);
		//
		if (rectmask_input.width>0 && rectmask_input.height > 0) {
			ImageMaskCut = mask(rectmask_input).clone();
			this->offsetMaskCut_x = rectmask_input.x;
			this->offsetMaskCut_y = rectmask_input.y;
			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = this->ImageMaskCut.cols;
			this->maskrect.height = this->ImageMaskCut.rows;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
		else {
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1);
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}

	}
}






bool InsVision2DBase::SetMaskImage(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, int offsetx, int offsety, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight) {
	//【情况1】输入MaskImage格式(通道)有问题直接退出
	if (MaskImage.channels != 1) {
		return false;
	}
	//
	if (this->flagMask == 1) {
		//【情况2】之前绘制了ROI，计算ROI和MaskImage的交集覆盖原Mask图
		cv::Mat mask(MaskImage.height, MaskImage.width, CV_8UC1, MaskImage.data, MaskImage.stride);
		cv::Rect rectmask_input = cv::boundingRect(mask);
		rectmask_input.x + offsetx;
		rectmask_input.y + offsety;
		//
		int newx = max(int(this->maskrect.x), rectmask_input.x);
		int newy = max(int(this->maskrect.y), rectmask_input.y);
		int newwidth = min(min(int(this->maskrect.x + this->maskrect.width), int(rectmask_input.x + rectmask_input.width)), InputImageWidth) - newx;
		int newheight = min(min(int(this->maskrect.y + this->maskrect.height), int(rectmask_input.y + rectmask_input.height)),InputImageHeight) - newy;
		//
		if (newwidth <= 0 || newheight <= 0) {
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1);
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
		else {
			cv::Mat temp = this->ImageMaskCut.clone();
			this->ImageMaskCut.setTo(0);
			for (int r = newy; r < newy+newheight; r++) {
				uchar* data_temp = temp.ptr<uchar>(r - this->maskrect.y);
				uchar* data_roi = this->ImageMaskCut.ptr<uchar>(r - this->maskrect.y);
				uchar* data_mask = mask.ptr<uchar>(r- offsety);
				for (int c = newx; c < newx+newwidth; c++) {
					if (data_mask[c-offsetx] != 0 && data_temp[c - int(this->maskrect.x)]!=0) {
						data_roi[c - int(this->maskrect.x)] = 1;
					}
				}
			}
			//
			cv::Rect r = boundingRect(this->ImageMaskCut);
			this->ImageMaskCut = this->ImageMaskCut(r).clone();
			this->offsetMaskCut_x += r.x;
			this->offsetMaskCut_y += r.y;
			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = r.width;
			this->maskrect.height = r.height;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
	}
	else {
		//【情况4】之前为无ROI模式
		this->flagMask = 1;
		//
		cv::Mat mask(MaskImage.height, MaskImage.width, CV_8UC1, MaskImage.data, MaskImage.stride);
		cv::Rect rectmask_input = cv::boundingRect(mask);
		//
		int newwidth = min(int(rectmask_input.x + rectmask_input.width+offsetx), InputImageWidth) - rectmask_input.x;
		int newheight = min(int(rectmask_input.y + rectmask_input.height+offsety), InputImageHeight) - rectmask_input.y;
		//
		if (newwidth <= 0 || newheight <= 0) {
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1);
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
		else {
			ImageMaskCut = mask(cv::Rect(rectmask_input.x, rectmask_input.y,newwidth,newheight)).clone();
			//
			this->offsetMaskCut_x = rectmask_input.x+offsetx;
			this->offsetMaskCut_y = rectmask_input.y+offsety;
			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = this->ImageMaskCut.cols;
			this->maskrect.height = this->ImageMaskCut.rows;
			//
			ROIx = this->maskrect.x;
			ROIy = this->maskrect.y;
			ROIwidth = this->maskrect.width;
			ROIheight = this->maskrect.height;
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}

	}
	//
	if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		return true;
	}
}






bool InsVision2DBase::SetMaskImage_16range(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight) {
	//【情况1】输入MaskImage格式(通道、尺寸)有问题直接退出
	if (MaskImage.channels != 1 || MaskImage.width != InputImageWidth || MaskImage.height != InputImageHeight) {
		return false;
	}
	if (this->flagMask == 1) {
		//【情况2】之前绘制了ROI，计算ROI和MaskImage的交集覆盖原Mask图
		cv::Mat mask(MaskImage.height, MaskImage.width, CV_8UC1, MaskImage.data, MaskImage.stride);
		cv::Rect rectmask_input(0, 0, MaskImage.width, MaskImage.height);
		//
		for (int r = this->maskrect.y; r < this->maskrect.y + this->maskrect.height; r++) {
			uchar* data_roi = this->ImageMaskCut.ptr<uchar>(r - this->maskrect.y);
			uchar* data_mask = mask.ptr<uchar>(r);
			//
			for (int c = this->maskrect.x; c < this->maskrect.x + this->maskrect.width; c++) {
				if (r < 0 || r >= MaskImage.height ||
					c < 0 || c >= MaskImage.width) {
					continue;
				}
				if (data_mask[c] == 0) {
					data_roi[c - int(this->maskrect.x)] = 0;
				}
			}
		}
		//
		if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			return true;
		}
	}
	else {
		//【情况4】之前为无ROI模式
		this->flagMask = 1;
		//
		this->ImageMaskCut = cv::Mat(MaskImage.height, MaskImage.width, CV_8UC1, MaskImage.data, MaskImage.stride);
		cv::Rect rectmask_input(0,0, MaskImage.width, MaskImage.height);
		//
		if (rectmask_input.width > 0 && rectmask_input.height > 0) {
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = this->offsetMaskCut_x;
			this->maskrect.y = this->offsetMaskCut_y;
			this->maskrect.width = this->ImageMaskCut.cols;
			this->maskrect.height = this->ImageMaskCut.rows;
			//
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}
		else {
			this->ImageMaskCut = cv::Mat(0, 0, CV_8UC1);
			this->offsetMaskCut_x = 0;
			this->offsetMaskCut_y = 0;
			this->maskrect.x = 0;
			this->maskrect.y = 0;
			this->maskrect.width = 0;
			this->maskrect.height = 0;
			//
			if (this->ImageMaskCut.cols == 0 || this->ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				return true;
			}
		}

	}
}










//【计算ROI尺寸】

void InsVision2DBase::PolygonROIOffset(InsPolygon polygon, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height) {
	cv::Rect rect = boundingRect(polygon.points);
	x = max(rect.x, 0);
	y = max(rect.y, 0);
	width = max(int(InputImageWidth - x), 0);
	height = max(int(InputImageHeight - y), 0);
}


void InsVision2DBase::EllipseROIOffset(InsEllipse ellipse, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height) {
	double ellipse_x = ellipse.Center.x;
	double ellipse_y = ellipse.Center.y;
	double ellipse_r1 = ellipse.RadiusL;
	double ellipse_r2 = ellipse.RadiusS;
	double ellipse_angle = ellipse.angle;
	//
	vector<cv::Point> pointsellipse;
	cv::ellipse2Poly(cv::Point(ellipse_x, ellipse_y), cv::Size(ellipse_r1, ellipse_r2), RAD2DEG(ellipse_angle), 0, 360, 2, pointsellipse);
	cv::Rect rect = cv::boundingRect(pointsellipse);
	x = max(rect.x, 0);
	y = max(rect.y, 0);
	width = max(int(InputImageWidth - x), 0);
	height = max(int(InputImageHeight - y), 0);
}



void InsVision2DBase::RectangleROIOffset(InsRectangle rectangle, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height) {
	x = max(rectangle.x, 0.0);
	y = max(rectangle.y, 0.0);
	width = max(int(InputImageWidth - x), 0);
	height = max(int(InputImageHeight - y), 0);

}

