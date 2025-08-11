#include <immintrin.h>
#include"InsAffineTransformTool.h"

__m256 abs_m256(__m256 x) {
	__m256 signBitsMask = _mm256_set1_ps(-0.0f);

	// 将输入寄存器的每个元素的符号位取反，并与原始寄存器进行按位与操作
	x = _mm256_andnot_ps(signBitsMask, x);

	return x;
}


bool InsAffineTransformTool::Run_AVX(const cv::Mat& imageInput, cv::Mat& imageResult, cv::Mat& imageResultMask, ccInsAffinedRect ROI, int IfROI) {


	__m256 all1_256 = { 1,1,1,1,1,1,1,1 };
	__m256 halfones_256 = _mm256_set1_ps(0.5);
	__m256 fuones_256 = _mm256_set1_ps(-1.0f);
	__m256 highBitsMask_256 = _mm256_set1_ps(1.0f);
	__m256 onehalfones_256 = _mm256_set1_ps(1.5);
	__m256 halfones256 = _mm256_set1_ps(0.5);
	__m256 fuones256 = _mm256_set1_ps(-1.0f);
	__m256 highBitsMask256 = _mm256_set1_ps(1.0f);
	__m256 onehalfones256 = _mm256_set1_ps(1.5);

	start = static_cast<double>(cv::getTickCount());

	int height = imageInput.rows;
	int width = imageInput.cols;
	if (width == 0 || height == 0) {
		return false;
	}

	//[0]如果用户是想用当前的工具实现resize的功能
	if (IfROI == 0) {
		//
		int resultheight = (int)round(ROI.SideYLength)*this->ScalingY;
		int resultwidth = (int)round(ROI.SideXLength)*this->ScalingX;
		//
		cv::resize(imageInput, imageResult, cv::Size(resultwidth, resultheight), 0, 0, cv::INTER_CUBIC);
		//
		if (this->IfCreateOutputMask != 0) {
			imageResultMask = cv::Mat(resultheight, resultwidth, CV_8UC1, cv::Scalar(1));
		}
		else {
			imageResultMask = cv::Mat(0, 0, CV_8UC1);
		}
	}



	//[1]计算ROI的四个顶点

	//cv::RotatedRect ROIRotatedRect;
	//ROIRotatedRect.center.x = ROI.CenterX;
	//ROIRotatedRect.center.y = ROI.CenterY;
	//ROIRotatedRect.size.width = ROI.SideXLength;
	//ROIRotatedRect.size.height = ROI.SideYLength;
	//ROIRotatedRect.angle = RAD2DEG(ROI.Rotation);
	//vector<cv::Point2f> pointsROI = points_RotatedRect(ROIRotatedRect);

	vector<cv::Point2f> pointsROI = ComputeVertices(ROI);




	//[2]判断ROI是否存在越界,当error模式下越界直接返回
	if (this->ClipMode == 2) {
		float Minx, Miny, Maxx, Maxy;
		Minx = CountMin({ pointsROI[0].x,pointsROI[1].x, pointsROI[2].x, pointsROI[3].x });
		Miny = CountMin({ pointsROI[0].y,pointsROI[1].y, pointsROI[2].y, pointsROI[3].y });
		Maxx = CountMax({ pointsROI[0].x,pointsROI[1].x, pointsROI[2].x, pointsROI[3].x });
		Maxy = CountMax({ pointsROI[0].y,pointsROI[1].y, pointsROI[2].y, pointsROI[3].y });
		//
		if (Minx<0 || Miny<0 || Maxx>width || Maxy>height) {
			//直接报错
			if (imageInput.channels() == 1) {
				if (imageInput.type() == CV_8UC1) {
					imageResult = cv::Mat(0, 0, CV_8UC1);
					imageResultMask = cv::Mat(0, 0, CV_8UC1);
				}
				else {
					imageResult = cv::Mat(0, 0, CV_16UC1);
					imageResultMask = cv::Mat(0, 0, CV_8UC1);
				}
			}
			else {
				imageResult = cv::Mat(0, 0, CV_8UC3);
				imageResultMask = cv::Mat(0, 0, CV_8UC1);
			}
			return false;
		}
	}


	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//[3]
	//[3-1]
	int resultheight = (int)round(ROI.SideYLength)*this->ScalingY;
	int resultwidth = (int)round(ROI.SideXLength)*this->ScalingX;
	//
	if (imageInput.channels() == 1) {
		if (imageInput.type() == CV_8UC1) {
			imageResult = cv::Mat(resultheight, resultwidth, CV_8UC1, cv::Scalar(this->ClipFillValue));
		}
		else {
			imageResult = cv::Mat(resultheight, resultwidth, CV_16UC1, cv::Scalar(this->ClipFillValue));
		}
	}
	else {
		imageResult = cv::Mat(resultheight, resultwidth, CV_8UC3, cv::Scalar(this->ClipFillPlane0Value, this->ClipFillPlane1Value, this->ClipFillPlane2Value));
	}
	//[3-2]
	if (this->IfCreateOutputMask != 0) {
		imageResultMask = cv::Mat(resultheight, resultwidth, CV_8UC1, cv::Scalar(255));
	}
	else {
		imageResultMask = cv::Mat(0, 0, CV_8UC1);
	}



	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//[4]
	vector<cv::Point2f> src{ pointsROI[0] ,pointsROI[1] ,pointsROI[2] };
	vector<cv::Point2f> dst = { cv::Point2f(0, resultheight), cv::Point2f(0, 0), cv::Point2d(resultwidth, 0) };
	//
	//cv::Mat M = cv::getAffineTransform(src, dst);
	cv::Mat MInvert = cv::getAffineTransform(dst, src);
	Eigen::Matrix<double, 2, 2> matrixtransform;
	matrixtransform(0, 0) = MInvert.at<double>(0, 0);
	matrixtransform(0, 1) = MInvert.at<double>(0, 1);
	matrixtransform(1, 0) = MInvert.at<double>(1, 0);
	matrixtransform(1, 1) = MInvert.at<double>(1, 1);
	double translationX = MInvert.at<double>(0, 2);
	double translationY = MInvert.at<double>(1, 2);
	//
	int flagcount = 0;
	//
	//[5]加速准备
	double m00 = MInvert.at<double>(0, 0);
	double m01 = MInvert.at<double>(0, 1);
	double m10 = MInvert.at<double>(1, 0);
	double m11 = MInvert.at<double>(1, 1);
	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
	double m02_ori = MInvert.at<double>(0, 2);
	double m12_ori = MInvert.at<double>(1, 2);
	//
	float p1s[8];
	float p2s[8];
	float p3s[8];
	float p4s[8];
	alignas(32) float floatValues[8];
	float x_lows_[8], y_lows_[8];
	__m256 m00s = _mm256_set1_ps(m00);
	__m256 m10s = _mm256_set1_ps(m10);
	__m256 m01s = _mm256_set1_ps(m01);
	__m256 m11s = _mm256_set1_ps(m11);
	__m256 m02s = _mm256_set1_ps(m02_ori);
	__m256 m12s = _mm256_set1_ps(m12_ori);
	//
	int temp, tempa, tempb;




	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//
	if (imageInput.channels() == 1) {
		if (imageInput.type() == CV_8UC1) {
			//
			uchar* ImageInputdata = imageInput.data;
			int ImageInputstep = imageInput.step;
			//
			float m01r = m02 - m01;
			float m11r = m12 - m11;
			//8位灰度图像
			for (int r = 0; r < resultheight; r++) {
				//
				m01r += m01;
				m11r += m11;
				//
				float x_ori = m01r - m00;
				float y_ori = m11r - m10;
				//
				__m256 x_oris_r = _mm256_add_ps(_mm256_mul_ps(m01s, _mm256_set1_ps(r + 0.5)), m02s);
				__m256 y_oris_r = _mm256_add_ps(_mm256_mul_ps(m11s, _mm256_set1_ps(r + 0.5)), m12s);
				//
				double x_ori_r = m01 * (r + 0.5) + m02_ori;
				double y_ori_r = m11 * (r + 0.5) + m12_ori;
				//
				uchar* ImageResultdata = imageResult.ptr<uchar>(r);
				//
				int c = 0;
				for (; c < resultwidth - 7; c += 8) {
					__m256 inputxs = _mm256_set_ps(c + 7.5, c + 6.5, c + 5.5, c + 4.5, c + 3.5, c + 2.5, c + 1.5, c + 0.5);
					//将目标点map回原图
					__m256 x_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m00s), x_oris_r);
					__m256 y_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m10s), y_oris_r);
					//
					__m256 x_ori_floors = _mm256_floor_ps(x_oris);
					__m256 y_ori_floors = _mm256_floor_ps(y_oris);
					__m256 xtemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(x_oris, x_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
					__m256 x_lows = _mm256_add_ps(x_ori_floors, xtemp);
					__m256 ytemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(y_oris, y_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
					__m256 y_lows = _mm256_add_ps(y_ori_floors, ytemp);
					//
					__m256 as_temp = _mm256_sub_ps(_mm256_sub_ps(y_oris, y_lows), halfones_256);
					__m256 a = abs_m256(as_temp);
					__m256 bs_temp = _mm256_add_ps(_mm256_sub_ps(x_lows, x_oris), onehalfones_256);
					__m256 b = abs_m256(bs_temp);
					//
					//如果越界，设为0
					_mm256_storeu_ps(x_lows_, x_lows);
					_mm256_storeu_ps(y_lows_, y_lows);
					//
					for (int i = 0; i < 8; i++) {
						int x_low = x_lows_[i];
						int y_low = y_lows_[i];
						//
						if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
							//存在出界
							if (this->IfCreateOutputMask != 0) {
								imageResultMask.at<uchar>(r, c + i) = 0;
							}
							//
							p1s[i] = this->ClipFillValue;
							p2s[i] = this->ClipFillValue;
							p3s[i] = this->ClipFillValue;
							p4s[i] = this->ClipFillValue;
							continue;
						}
						else {
							//
							p1s[i] = ImageInputdata[y_low*ImageInputstep + x_low];
							p2s[i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
							p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
							p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
						}
					}
					//
					__m256 p1 = _mm256_load_ps(p1s);
					__m256 p2 = _mm256_load_ps(p2s);
					__m256 p3 = _mm256_load_ps(p3s);
					__m256 p4 = _mm256_load_ps(p4s);
					//
					__m256 a_1 = _mm256_sub_ps(all1_256, a);
					__m256 b_1 = _mm256_sub_ps(all1_256, b);
					//
					__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
					__m256 temp2 = _mm256_add_ps(temp1, _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a));
					//
					_mm256_storeu_ps(floatValues, temp2);
					for (int i = 0; i < 8; ++i) {
						// 确保值在 0-255 范围内，并强制转换为 uchar
						ImageResultdata[c + i] = static_cast<unsigned char>(std::min(std::max(floatValues[i], 0.0f), 255.0f));
					}
				}
				//
				for (; c < resultwidth; c++) {
					//
					double x_ori, y_ori;
					MapPoint(c + 0.5, r + 0.5, x_ori, y_ori, m00, m01, m10, m11, translationX, translationY);
					//
					int x_low, y_low, x_up, y_up;
					if (x_ori - floor(x_ori) > 0.5) {
						x_low = floor(x_ori);
						x_up = floor(x_ori) + 1;
					}
					else {
						x_low = floor(x_ori) - 1;
						x_up = floor(x_ori);
					}
					if (y_ori - floor(y_ori) > 0.5) {
						y_low = floor(y_ori);
						y_up = floor(y_ori) + 1;
					}
					else {
						y_low = floor(y_ori) - 1;
						y_up = floor(y_ori);
					}
					//
					flagcount = 0;
					if (x_low < 0 || x_low >= width) {
						flagcount++;
					}
					if (y_low < 0 || y_low >= height) {
						flagcount++;
					}
					if (x_up < 0 || x_up >= width) {
						flagcount++;
					}
					if (y_up < 0 || y_up >= height) {
						flagcount++;
					}
					//
					if (flagcount > 0) {
						//存在出界
						if (this->IfCreateOutputMask != 0) {
							imageResultMask.at<uchar>(r, c) = 0;
						}
						continue;
					}
					else {
						float p1 = 0, p2 = 0, p3 = 0, p4 = 0;
						p1 = imageInput.at<uchar>(y_low, x_low);
						p2 = imageInput.at<uchar>(y_low, x_up);
						p3 = imageInput.at<uchar>(y_up, x_up);
						p4 = imageInput.at<uchar>(y_up, x_low);
						//
						float a = abs(y_ori - (y_low + 0.5));
						float b = abs(x_up + 0.5 - x_ori);
						//
						int grayvalReal = floor(((1 - a)*(p2*(1 - b) + p1 * b) + a * (p3*(1 - b) + p4 * b)));
						ImageResultdata[c] = grayvalReal;
					}
				}
			}
		}
		else {
			//
			const ushort* ImageInputdata = imageInput.ptr<ushort>(0);
			int ImageInputstep = imageInput.step;
			//
			float m01r = m02 - m01;
			float m11r = m12 - m11;
			//16位灰度图像
			for (int r = 0; r < resultheight; r++) {
				//
				m01r += m01;
				m11r += m11;
				//
				float x_ori = m01r - m00;
				float y_ori = m11r - m10;
				//
				__m256 x_oris_r = _mm256_add_ps(_mm256_mul_ps(m01s, _mm256_set1_ps(r + 0.5)), m02s);
				__m256 y_oris_r = _mm256_add_ps(_mm256_mul_ps(m11s, _mm256_set1_ps(r + 0.5)), m12s);
				//
				double x_ori_r = m01 * (r + 0.5) + m02_ori;
				double y_ori_r = m11 * (r + 0.5) + m12_ori;
				//
				ushort* ImageResultdata = imageResult.ptr<ushort>(r);
				//
				int c = 0;
				for (; c < resultwidth - 7; c += 8) {
					__m256 inputxs = _mm256_set_ps(c + 7.5, c + 6.5, c + 5.5, c + 4.5, c + 3.5, c + 2.5, c + 1.5, c + 0.5);
					//将目标点map回原图
					__m256 x_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m00s), x_oris_r);
					__m256 y_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m10s), y_oris_r);
					//
					__m256 x_ori_floors = _mm256_floor_ps(x_oris);
					__m256 y_ori_floors = _mm256_floor_ps(y_oris);
					__m256 xtemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(x_oris, x_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
					__m256 x_lows = _mm256_add_ps(x_ori_floors, xtemp);
					__m256 ytemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(y_oris, y_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
					__m256 y_lows = _mm256_add_ps(y_ori_floors, ytemp);
					//
					__m256 as_temp = _mm256_sub_ps(_mm256_sub_ps(y_oris, y_lows), halfones_256);
					__m256 a = abs_m256(as_temp);
					__m256 bs_temp = _mm256_add_ps(_mm256_sub_ps(x_lows, x_oris), onehalfones_256);
					__m256 b = abs_m256(bs_temp);
					//
					//如果越界，设为0
					_mm256_storeu_ps(x_lows_, x_lows);
					_mm256_storeu_ps(y_lows_, y_lows);
					//
					for (int i = 0; i < 8; i++) {
						int x_low = x_lows_[i];
						int y_low = y_lows_[i];
						//
						if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
							//存在出界
							if (this->IfCreateOutputMask != 0) {
								imageResultMask.at<uchar>(r, c + i) = 0;
							}
							//
							p1s[i] = this->ClipFillValue;
							p2s[i] = this->ClipFillValue;
							p3s[i] = this->ClipFillValue;
							p4s[i] = this->ClipFillValue;
							continue;
						}
						else {
							//
							p1s[i] = ImageInputdata[y_low*ImageInputstep / 2 + x_low];
							p2s[i] = ImageInputdata[y_low*ImageInputstep / 2 + (x_low + 1)];
							p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep / 2 + (x_low + 1)];
							p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep / 2 + x_low];
						}
					}
					//
					__m256 p1 = _mm256_load_ps(p1s);
					__m256 p2 = _mm256_load_ps(p2s);
					__m256 p3 = _mm256_load_ps(p3s);
					__m256 p4 = _mm256_load_ps(p4s);
					//
					__m256 a_1 = _mm256_sub_ps(all1_256, a);
					__m256 b_1 = _mm256_sub_ps(all1_256, b);
					//
					__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
					__m256 temp2 = _mm256_add_ps(temp1, _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a));
					//
					_mm256_storeu_ps(floatValues, temp2);
					for (int i = 0; i < 8; ++i) {
						// 确保值在 0-255 范围内，并强制转换为 uchar
						ImageResultdata[c + i] = static_cast<ushort>(std::min(std::max(floatValues[i], 0.0f), 65535.0f));
					}
				}
				//
				for (; c < resultwidth; c++) {
					//
					double x_ori, y_ori;
					MapPoint(c + 0.5, r + 0.5, x_ori, y_ori, m00, m01, m10, m11, translationX, translationY);
					//
					int x_low, y_low, x_up, y_up;
					if (x_ori - floor(x_ori) > 0.5) {
						x_low = floor(x_ori);
						x_up = floor(x_ori) + 1;
					}
					else {
						x_low = floor(x_ori) - 1;
						x_up = floor(x_ori);
					}
					if (y_ori - floor(y_ori) > 0.5) {
						y_low = floor(y_ori);
						y_up = floor(y_ori) + 1;
					}
					else {
						y_low = floor(y_ori) - 1;
						y_up = floor(y_ori);
					}
					//
					flagcount = 0;
					if (x_low < 0 || x_low >= width) {
						flagcount++;
					}
					if (y_low < 0 || y_low >= height) {
						flagcount++;
					}
					if (x_up < 0 || x_up >= width) {
						flagcount++;
					}
					if (y_up < 0 || y_up >= height) {
						flagcount++;
					}
					//
					if (flagcount > 0) {
						//全部出界
						if (this->IfCreateOutputMask != 0) {
							imageResultMask.at<uchar>(r, c) = 0;
						}
						continue;
					}
					else {
						float p1 = 0, p2 = 0, p3 = 0, p4 = 0;
						p1 = imageInput.at<ushort>(y_low, x_low);
						p2 = imageInput.at<ushort>(y_low, x_up);
						p3 = imageInput.at<ushort>(y_up, x_up);
						p4 = imageInput.at<ushort>(y_up, x_low);
						//
						float a = abs(y_ori - (y_low + 0.5));
						float b = abs(x_up + 0.5 - x_ori);
						//
						int grayvalReal = floor(((1 - a)*(p2*(1 - b) + p1 * b) + a * (p3*(1 - b) + p4 * b)));
						ImageResultdata[c] = grayvalReal;
					}
				}

			}
		}
	}
	else {
		//彩色图像
		float p1sb[8];
		float p2sb[8];
		float p3sb[8];
		float p4sb[8];
		alignas(32) float floatValuesb[8];
		float p1sg[8];
		float p2sg[8];
		float p3sg[8];
		float p4sg[8];
		alignas(32) float floatValuesg[8];
		float p1sr[8];
		float p2sr[8];
		float p3sr[8];
		float p4sr[8];
		alignas(32) float floatValuesr[8];
		//
		const uchar* ImageInputdata = imageInput.ptr<uchar>(0);
		int ImageInputstep = imageInput.step;
		//
		float m01r = m02 - m01;
		float m11r = m12 - m11;
		//
		for (int r = 0; r < resultheight; r++) {
			//
			m01r += m01;
			m11r += m11;
			//
			float x_ori = m01r - m00;
			float y_ori = m11r - m10;
			//
			__m256 x_oris_r = _mm256_add_ps(_mm256_mul_ps(m01s, _mm256_set1_ps(r + 0.5)), m02s);
			__m256 y_oris_r = _mm256_add_ps(_mm256_mul_ps(m11s, _mm256_set1_ps(r + 0.5)), m12s);
			//
			double x_ori_r = m01 * (r + 0.5) + m02_ori;
			double y_ori_r = m11 * (r + 0.5) + m12_ori;
			//
			cv::Vec3b* ImageResultdata = imageResult.ptr<cv::Vec3b>(r);
			//
			int c = 0;
			for (; c < resultwidth - 7; c += 8) {
				__m256 inputxs = _mm256_set_ps(c + 7.5, c + 6.5, c + 5.5, c + 4.5, c + 3.5, c + 2.5, c + 1.5, c + 0.5);
				//将目标点map回原图
				__m256 x_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m00s), x_oris_r);
				__m256 y_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m10s), y_oris_r);
				//
				__m256 x_ori_floors = _mm256_floor_ps(x_oris);
				__m256 y_ori_floors = _mm256_floor_ps(y_oris);
				__m256 xtemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(x_oris, x_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
				__m256 x_lows = _mm256_add_ps(x_ori_floors, xtemp);
				__m256 ytemp = _mm256_mul_ps(_mm256_and_ps(_mm256_cmp_ps(_mm256_sub_ps(y_oris, y_ori_floors), halfones_256, _CMP_LE_OQ), highBitsMask_256), fuones_256);
				__m256 y_lows = _mm256_add_ps(y_ori_floors, ytemp);
				//
				__m256 as_temp = _mm256_sub_ps(_mm256_sub_ps(y_oris, y_lows), halfones_256);
				__m256 a = abs_m256(as_temp);
				__m256 bs_temp = _mm256_add_ps(_mm256_sub_ps(x_lows, x_oris), onehalfones_256);
				__m256 b = abs_m256(bs_temp);
				//
				//如果越界，设为0
				_mm256_storeu_ps(x_lows_, x_lows);
				_mm256_storeu_ps(y_lows_, y_lows);
				//
				for (int i = 0; i < 8; i++) {
					int x_low = x_lows_[i];
					int y_low = y_lows_[i];
					//
					if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
						//存在出界
						if (this->IfCreateOutputMask != 0) {
							imageResultMask.at<uchar>(r, c + i) = 0;
						}
						//
						p1sb[i] = this->ClipFillPlane0Value;
						p2sb[i] = this->ClipFillPlane0Value;
						p3sb[i] = this->ClipFillPlane0Value;
						p4sb[i] = this->ClipFillPlane0Value;
						//
						p1sg[i] = this->ClipFillPlane1Value;
						p2sg[i] = this->ClipFillPlane1Value;
						p3sg[i] = this->ClipFillPlane1Value;
						p4sg[i] = this->ClipFillPlane1Value;
						//
						p1sr[i] = this->ClipFillPlane2Value;
						p2sr[i] = this->ClipFillPlane2Value;
						p3sr[i] = this->ClipFillPlane2Value;
						p4sr[i] = this->ClipFillPlane2Value;
						continue;
					}
					else {
						p1sb[i] = ImageInputdata[y_low*ImageInputstep + x_low * 3];
						p2sb[i] = ImageInputdata[y_low*ImageInputstep + (x_low + 1) * 3];
						p3sb[i] = ImageInputdata[(y_low + 1)*ImageInputstep + (x_low + 1) * 3];
						p4sb[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low * 3];
						//
						p1sg[i] = ImageInputdata[y_low*ImageInputstep + x_low * 3 + 1];
						p2sg[i] = ImageInputdata[y_low*ImageInputstep + (x_low + 1) * 3 + 1];
						p3sg[i] = ImageInputdata[(y_low + 1)*ImageInputstep + (x_low + 1) * 3 + 1];
						p4sg[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low * 3 + 1];
						//
						p1sr[i] = ImageInputdata[y_low*ImageInputstep + x_low * 3 + 2];
						p2sr[i] = ImageInputdata[y_low*ImageInputstep + (x_low + 1) * 3 + 2];
						p3sr[i] = ImageInputdata[(y_low + 1)*ImageInputstep + (x_low + 1) * 3 + 2];
						p4sr[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low * 3 + 2];
					}
				}
				//
				__m256 a_1 = _mm256_sub_ps(all1_256, a);
				__m256 b_1 = _mm256_sub_ps(all1_256, b);
				//
				__m256 p1b = _mm256_load_ps(p1sb);
				__m256 p2b = _mm256_load_ps(p2sb);
				__m256 p3b = _mm256_load_ps(p3sb);
				__m256 p4b = _mm256_load_ps(p4sb);
				__m256 temp1b = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1b, b), _mm256_mul_ps(p2b, b_1)), a_1);
				__m256 temp2b = _mm256_add_ps(temp1b, _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4b, b), _mm256_mul_ps(p3b, b_1)), a));
				_mm256_storeu_ps(floatValuesb, temp2b);
				//
				__m256 p1g = _mm256_load_ps(p1sg);
				__m256 p2g = _mm256_load_ps(p2sg);
				__m256 p3g = _mm256_load_ps(p3sg);
				__m256 p4g = _mm256_load_ps(p4sg);
				__m256 temp1g = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1g, b), _mm256_mul_ps(p2g, b_1)), a_1);
				__m256 temp2g = _mm256_add_ps(temp1g, _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4g, b), _mm256_mul_ps(p3g, b_1)), a));
				_mm256_storeu_ps(floatValuesg, temp2g);
				//
				__m256 p1r = _mm256_load_ps(p1sr);
				__m256 p2r = _mm256_load_ps(p2sr);
				__m256 p3r = _mm256_load_ps(p3sr);
				__m256 p4r = _mm256_load_ps(p4sr);
				__m256 temp1r = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1r, b), _mm256_mul_ps(p2r, b_1)), a_1);
				__m256 temp2r = _mm256_add_ps(temp1r, _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4r, b), _mm256_mul_ps(p3r, b_1)), a));
				_mm256_storeu_ps(floatValuesr, temp2r);
				//
				for (int i = 0; i < 8; ++i) {
					// 确保值在 0-255 范围内，并强制转换为 uchar
					ImageResultdata[c + i][0] = static_cast<uchar>(std::min(std::max(floatValuesb[i], 0.0f), 255.0f));
					ImageResultdata[c + i][1] = static_cast<uchar>(std::min(std::max(floatValuesg[i], 0.0f), 255.0f));
					ImageResultdata[c + i][2] = static_cast<uchar>(std::min(std::max(floatValuesr[i], 0.0f), 255.0f));
				}
			}
			//
			for (; c < resultwidth; c++) {
				//
				double x_ori, y_ori;
				MapPoint(c + 0.5, r + 0.5, x_ori, y_ori, m00, m01, m10, m11, translationX, translationY);
				//
				int x_low, y_low, x_up, y_up;
				if (x_ori - floor(x_ori) > 0.5) {
					x_low = floor(x_ori);
					x_up = floor(x_ori) + 1;
				}
				else {
					x_low = floor(x_ori) - 1;
					x_up = floor(x_ori);
				}
				if (y_ori - floor(y_ori) > 0.5) {
					y_low = floor(y_ori);
					y_up = floor(y_ori) + 1;
				}
				else {
					y_low = floor(y_ori) - 1;
					y_up = floor(y_ori);
				}
				//处理为0
				flagcount = 0;
				if (x_low < 0 || x_low >= width) {
					flagcount++;
				}
				if (y_low < 0 || y_low >= height) {
					flagcount++;
				}
				if (x_up < 0 || x_up >= width) {
					flagcount++;
				}
				if (y_up < 0 || y_up >= height) {
					flagcount++;
				}
				//
				if (flagcount > 0) {
					//全部出界
					if (this->IfCreateOutputMask != 0) {
						imageResultMask.at<uchar>(r, c) = 0;
					}
					continue;
				}
				else {
					cv::Vec3b p1 = { 0,0,0 }, p2 = { 0,0,0 }, p3 = { 0,0,0 }, p4 = { 0,0,0 };
					p1 = imageInput.at<cv::Vec3b>(y_low, x_low);
					p2 = imageInput.at<cv::Vec3b>(y_low, x_up);
					p3 = imageInput.at<cv::Vec3b>(y_up, x_up);
					p4 = imageInput.at<cv::Vec3b>(y_up, x_low);
					//
					float a = abs(y_ori - (y_low + 0.5));
					float b = abs(x_up + 0.5 - x_ori);
					//
					ImageResultdata[c][0] = round(((1 - a)*(p2[0] * (1 - b) + p1[0] * b) + a * (p3[0] * (1 - b) + p4[0] * b)));
					ImageResultdata[c][1] = round(((1 - a)*(p2[1] * (1 - b) + p1[1] * b) + a * (p3[1] * (1 - b) + p4[1] * b)));
					ImageResultdata[c][2] = round(((1 - a)*(p2[2] * (1 - b) + p1[2] * b) + a * (p3[2] * (1 - b) + p4[2] * b)));
				}

			}
		}
	}




	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	return true;

}

