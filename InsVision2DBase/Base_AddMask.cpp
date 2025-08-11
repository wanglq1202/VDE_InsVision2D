#include"pch.h"
#include"InsVision2DBase.h"
#include"DistanceLineEllipse.h"


//SSE实现

bool  InsVision2DBase::AddMaskCut(InsEllipse ellipse, int width, int height, int flag, int grayvalfront) {
	//
	cv::Mat _ImageMaskCut;
	cv::Rect _maskrect;
	double _offsetMaskCut_x;
	double _offsetMaskCut_y;
	//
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
		int rectangle_width = min(max((int)round(rect_x_end), 0), width - 1) - rectangle_x;
		int rectangle_height = min(max((int)round(rect_y_end), 0), height - 1) - rectangle_y;
		//
	    _maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		_offsetMaskCut_x = rectangle_x;
		_offsetMaskCut_y = rectangle_y;
		//






		//[3]生成第一版mask图
		_ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(_offsetMaskCut_x, _offsetMaskCut_y);

		if (rectangle_height == 0 || rectangle_width == 0) {
			_ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
			_offsetMaskCut_x = 0;
			_offsetMaskCut_y = 0;
			_maskrect.x = 0;
			_maskrect.y = 0;
			_maskrect.width = 0;
			_maskrect.height = 0;
			if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
				return false;
			}
			else {
				this->maskrects.push_back(_maskrect);
				this->ImageMaskCuts.push_back(_ImageMaskCut);
				this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
				this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
				this->flagMasks.push_back(1);
			}
		}

		////testcode
		cv::ellipse(_ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, cv::FILLED);

		//[4]绘制椭圆
		//获取所有临近边缘的点
		cv::ellipse(_ImageMaskCut, cv::RotatedRect(ellipse.Center - offset, cv::Size2f(ellipse.RadiusL * 2, ellipse.RadiusS * 2), RAD2DEG(ellipse.angle)), 1, 3, cv::LINE_8);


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
		int heightImageMaskCut = _ImageMaskCut.rows;
		int widthImageMaskCut = _ImageMaskCut.cols;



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
			uchar* data = _ImageMaskCut.ptr<uchar>(r);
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





		//[6]整理结果，生成最终的mask图
		_maskrect.x = _offsetMaskCut_x;
		_maskrect.y = _offsetMaskCut_y;
		_maskrect.width = _ImageMaskCut.cols;
		_maskrect.height = _ImageMaskCut.rows;



	}
	if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		this->maskrects.push_back(_maskrect);
		this->ImageMaskCuts.push_back(_ImageMaskCut);
		this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
		this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
		this->flagMasks.push_back(1);
	}
}



bool  InsVision2DBase::AddMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront) {
	//
	cv::Mat _ImageMaskCut;
	cv::Rect _maskrect;
	double _offsetMaskCut_x;
	double _offsetMaskCut_y;
	//
	if (polygon.points.size() == 0) {
		//【防呆1】点数小于3个，需要做特殊处理
		_ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		_offsetMaskCut_x = 0;
		_offsetMaskCut_y = 0;
		_maskrect.x = 0;
		_maskrect.y = 0;
		_maskrect.width = 0;
		_maskrect.height = 0;
		if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
			return false;
		}
		else {
			this->maskrects.push_back(_maskrect);
			this->ImageMaskCuts.push_back(_ImageMaskCut);
			this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
			this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
			this->flagMasks.push_back(1);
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
				_ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				_offsetMaskCut_x = rectangle_x;
				_offsetMaskCut_y = rectangle_y;
				_maskrect.x = rectangle_x;
				_maskrect.y = rectangle_y;
				_maskrect.width = _ImageMaskCut.cols;
				_maskrect.height = _ImageMaskCut.rows;
				if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					this->maskrects.push_back(_maskrect);
					this->ImageMaskCuts.push_back(_ImageMaskCut);
					this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
					this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
					this->flagMasks.push_back(1);
					return true;
				}
			}
			else if (abs(rect_x_start_floor - rect_x_end_floor) > 0.5 && abs(rect_y_start_floor - rect_y_end_floor) < 0.5) {
				int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
				int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
				int rectangle_width = min(max((int)round(rect_x_end), 0), width - 1) - rectangle_x;
				int rectangle_height = 1;
				if (rectangle_y > height - 1) {
					rectangle_height = 0;
				}
				_ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				_offsetMaskCut_x = rectangle_x;
				_offsetMaskCut_y = rectangle_y;
				_maskrect.x = rectangle_x;
				_maskrect.y = rectangle_y;
				_maskrect.width = _ImageMaskCut.cols;
				_maskrect.height = _ImageMaskCut.rows;
				if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					this->maskrects.push_back(_maskrect);
					this->ImageMaskCuts.push_back(_ImageMaskCut);
					this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
					this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
					this->flagMasks.push_back(1);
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
				_ImageMaskCut = cv::Mat::ones(rectangle_height, rectangle_width, CV_8UC1);
				_offsetMaskCut_x = rectangle_x;
				_offsetMaskCut_y = rectangle_y;
				_maskrect.x = rectangle_x;
				_maskrect.y = rectangle_y;
				_maskrect.width = _ImageMaskCut.cols;
				_maskrect.height = _ImageMaskCut.rows;
				if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					this->maskrects.push_back(_maskrect);
					this->ImageMaskCuts.push_back(_ImageMaskCut);
					this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
					this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
					this->flagMasks.push_back(1);
					return true;
				}
			}



			//2.
			int rectangle_x = min(max((int)round(rect_x_start), 0), width - 1);
			int rectangle_y = min(max((int)round(rect_y_start), 0), height - 1);
			int rectangle_width = min(max((int)round(rect_x_end), 0), width - 1) - rectangle_x;
			int rectangle_height = min(max((int)round(rect_y_end), 0), height - 1) - rectangle_y;
			//
			_maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
			_offsetMaskCut_x = rectangle_x;
			_offsetMaskCut_y = rectangle_y;
			//
			_ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
			if (rectangle_width == 0 || rectangle_height == 0) {
				_offsetMaskCut_x = 0;
				_offsetMaskCut_y = 0;
				_maskrect.x = 0;
				_maskrect.y = 0;
				_maskrect.width = 0;
				_maskrect.height = 0;
				if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
					return false;
				}
				else {
					this->maskrects.push_back(_maskrect);
					this->ImageMaskCuts.push_back(_ImageMaskCut);
					this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
					this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
					this->flagMasks.push_back(1);
					return true;
				}
			}

			//3.
			std::vector<cv::Point> pointsonsegment;
			std::vector<cv::Point> pointstest;
			int numpointstemp = polygon.points.size() - 1;
			for (int i = 0; i < numpointstemp; i++) {
				GetSegmentPoints_offset_frontback_morepoints(pointsonsegment, pointstest, polygon.points[i], polygon.points[i + 1], -_offsetMaskCut_x, -_offsetMaskCut_y);
			}



			////【实现3】
			cv::fillPoly(_ImageMaskCut, pointstest, 1);




			vector<int> flags;
			if (polygon.points.size() < 50) {
				flags = insmathobject.IfInPolygon_ROI(polygon, pointsonsegment, _offsetMaskCut_x, _offsetMaskCut_y, rectangle_width, rectangle_height);
				numpointstemp = pointsonsegment.size();
				for (int i = 0; i < numpointstemp; i++) {
					if (flags[i] == false) {
						_ImageMaskCut.at<uchar>(pointsonsegment[i]) = 0;
					}
				}
			}

			//


			_maskrect.x = _offsetMaskCut_x;
			_maskrect.y = _offsetMaskCut_y;
			_maskrect.width = _ImageMaskCut.cols;
			_maskrect.height = _ImageMaskCut.rows;

		}
	}
	if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		this->maskrects.push_back(_maskrect);
		this->ImageMaskCuts.push_back(_ImageMaskCut);
		this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
		this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
		this->flagMasks.push_back(1);
		return true;
	}
}






bool  InsVision2DBase::AddMaskCut(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront) {
	cv::Mat _ImageMaskCut;
	cv::Rect _maskrect;
	double _offsetMaskCut_x;
	double _offsetMaskCut_y;
	//
	if (ellipsalarc.radiusl < 0 || ellipsalarc.radiuss < 0 || ellipsalarc.radiusspan < 0 || abs(ellipsalarc.radiusspan - 1) < Accurateness) {
		_ImageMaskCut = cv::Mat(0, 0, CV_8UC1, grayvalfront);
		_offsetMaskCut_x = 0;
		_offsetMaskCut_y = 0;
		_maskrect.x = 0;
		_maskrect.y = 0;
		_maskrect.width = 0;
		_maskrect.height = 0;
		if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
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
		_maskrect = cv::Rect(rectangle_x, rectangle_y, rectangle_width, rectangle_height);
		_offsetMaskCut_x = rectangle_x;
		_offsetMaskCut_y = rectangle_y;

		//[3]生成第一版mask图
		_ImageMaskCut = cv::Mat::zeros(rectangle_height, rectangle_width, CV_8UC1);
		cv::Point2d offset(_offsetMaskCut_x, _offsetMaskCut_y);



		//[1]原始版本
		cv::ellipse(_ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusoutsidel, radiusoutsides),
			RAD2DEG(ellipsalarc.angle), anglestart, angleend, 1, cv::FILLED, cv::LINE_8);
		cv::ellipse(_ImageMaskCut, cv::Point2d(x, y) - offset, cv::Size(radiusinsidel, radiusinsides),
			RAD2DEG(ellipsalarc.angle), 0, 360, 0, cv::FILLED, cv::LINE_8);

		


		//[6]整理结果，生成最终的mask图
		cv::Rect recttemp = boundingRect(_ImageMaskCut);
		_ImageMaskCut = _ImageMaskCut(recttemp).clone();

		_offsetMaskCut_x += recttemp.x;
		_offsetMaskCut_y += recttemp.y;

		_maskrect.x = _offsetMaskCut_x;
		_maskrect.y = _offsetMaskCut_y;
		_maskrect.width = _ImageMaskCut.cols;
		_maskrect.height = _ImageMaskCut.rows;

	

		time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		start = static_cast<double>(cv::getTickCount());

	}
	if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		this->maskrects.push_back(_maskrect);
		this->ImageMaskCuts.push_back(_ImageMaskCut);
		this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
		this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
		this->flagMasks.push_back(1);
		return true;
	}
}





bool  InsVision2DBase::AddMaskCut(InsRectangle rectangle, int width, int height, int flag, int grayvalfront) {
	cv::Mat _ImageMaskCut;
	cv::Rect _maskrect;
	double _offsetMaskCut_x;
	double _offsetMaskCut_y;
	//
	int rectangle_x = max(min(int(round(rectangle.x)), width - 1), 0);
	int rectangle_y = max(min(int(round(rectangle.y)), height - 1), 0);
	int rectangle_width = max(min(int(round(rectangle.x + rectangle.width)), width - 1), 0) - rectangle_x;
	int rectangle_height = max(min(int(round(rectangle.y + rectangle.height)), height - 1), 0) - rectangle_y;
	//
	if (1) {    //flag != 0
		int height1 = min(rectangle_height, height - rectangle_y);
		int width1 = min(rectangle_width, width - rectangle_x);

		_ImageMaskCut = cv::Mat(height1, width1, CV_8UC1, 1);

		//截取mask图像至小图
		if (height1 < 1 || width1 < 1) {
			_offsetMaskCut_x = 0;
			_offsetMaskCut_y = 0;
			_maskrect.x = 0;
			_maskrect.y = 0;
			_maskrect.width = 0;
			_maskrect.height = 0;
			_ImageMaskCut = cv::Mat(0, 0, CV_8UC1, 1);
		}
		else {
			_offsetMaskCut_x = rectangle_x;
			_offsetMaskCut_y = rectangle_y;
			_maskrect.x = rectangle_x;
			_maskrect.y = rectangle_y;
			_maskrect.width = width1;
			_maskrect.height = height1;
		}
	}
	//
	if (_ImageMaskCut.cols == 0 || _ImageMaskCut.rows == 0) {
		return false;
	}
	else {
		this->maskrects.push_back(_maskrect);
		this->ImageMaskCuts.push_back(_ImageMaskCut);
		this->offsetMaskCut_xs.push_back(_offsetMaskCut_x);
		this->offsetMaskCut_ys.push_back(_offsetMaskCut_y);
		this->flagMasks.push_back(1);
		return true;
	}
}





bool InsVision2DBase::AddMaskCut() {
	//
	this->maskrects.push_back(cv::Rect(0,0,0,0));
	this->ImageMaskCuts.push_back(cv::Mat(0, 0, CV_8UC1));
	this->offsetMaskCut_xs.push_back(0);
	this->offsetMaskCut_ys.push_back(0);
	this->flagMasks.push_back(0);
	//
	return true;
}









void InsVision2DBase::clearMasks() {
	this-> maskrects.clear();
	this->ImageMaskCuts.clear();
	this->offsetMaskCut_xs.clear();
	this->offsetMaskCut_ys.clear();
	this->flagMasks.clear();
}
