#include <immintrin.h>
#include "CCaliperGraphics_Ins.h"



__m256 abs_m256(__m256 x) {
	__m256 signBitsMask = _mm256_set1_ps(-0.0f);

	// 将输入寄存器的每个元素的符号位取反，并与原始寄存器进行按位与操作
	x = _mm256_andnot_ps(signBitsMask, x);

	return x;
}



void CCalipers_Ins::GetEdgeFromCaliper_AVX(cv::Mat& ImageInput, Translationcaliper traslation, Selection selection, double dAngle)
{

	//
	__m256 all1_256 = { 1,1,1,1,1,1,1,1 };
	__m256 halfones_256 = _mm256_set1_ps(0.5);
	__m256 fuones_256 = _mm256_set1_ps(-1.0f);
	__m256 highBitsMask_256 = _mm256_set1_ps(1.0f);
	__m256 onehalfones_256 = _mm256_set1_ps(1.5);
	__m256 halfones256 = _mm256_set1_ps(0.5);
	__m256 fuones256 = _mm256_set1_ps(-1.0f);
	__m256 highBitsMask256 = _mm256_set1_ps(1.0f);
	__m256 onehalfones256 = _mm256_set1_ps(1.5);

	//
	double start, time1, time2, time3, time4;
	start = static_cast<double>(cv::getTickCount());


	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	cv::RotatedRect rMaskRegion(CaliperResult.center, cv::Size2f(m_dMeasureLength1, m_dMeasureLength2), -RAD2DEG(dAngle));
	vector<cv::Point2f> src = points_RotatedRect_3(rMaskRegion);
	//
	newStartIndex = 2;
	newEndIndex = m_dMeasureLength1 - 2;
	//【1】开始计算仿射变换后的卡尺数据
	vector<cv::Point2f> dst = { cv::Point2f(0, m_dMeasureLength2) ,cv::Point2f(0, 0),cv::Point2d(m_dMeasureLength1,0) };
	//
	cv::Mat MInvert = cv::getAffineTransform(dst, src);
	double m00 = MInvert.at<double>(0, 0);
	double m01 = MInvert.at<double>(0, 1);
	double m10 = MInvert.at<double>(1, 0);
	double m11 = MInvert.at<double>(1, 1);
	double m02 = MInvert.at<double>(0, 2) + m00 * 0.5 + m01 * 0.5;
	double m12 = MInvert.at<double>(1, 2) + m10 * 0.5 + m11 * 0.5;
	//
	double m02_ori = MInvert.at<double>(0, 2);
	double m12_ori = MInvert.at<double>(1, 2);
	//
	int int_MeasureLength2 = (int)round(m_dMeasureLength2);   //行数，投影长度
	int int_MeasureLength1 = (int)round(m_dMeasureLength1);   //列数，搜索长度


	int *flag_warpAffine_mask = (int *)calloc(int_MeasureLength1, sizeof(int));
	float *CaliperGrayval2 = (float *)calloc(int_MeasureLength1, sizeof(float));
	//
	float p1s[8];
	float p2s[8];
	float p3s[8];
	float p4s[8];
	//float *as = (float *)calloc(int_MeasureLength1, sizeof(float));
	//float *bs = (float *)calloc(int_MeasureLength1, sizeof(float));
	//

	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//
	__m256 m00s = _mm256_set1_ps(m00);
	__m256 m10s = _mm256_set1_ps(m10);
	__m256 m01s = _mm256_set1_ps(m01);
	__m256 m11s = _mm256_set1_ps(m11);
	__m256 m02s = _mm256_set1_ps(m02_ori);
	__m256 m12s = _mm256_set1_ps(m12_ori);
	//
	if (ImageInput.type() == CV_8U) {
		//
		uchar* ImageInputdata = ImageInput.data;
		int ImageInputstep = ImageInput.step;
		//
		float m01r = m02 - m01;
		float m11r = m12 - m11;
		//
		for (int r = 0; r < int_MeasureLength2; r++) {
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
			int c = 0;
			for (; c < int_MeasureLength1 - 7; c += 8) {
				__m256 inputxs = _mm256_set_ps(c + 7.5, c + 6.5, c + 5.5, c + 4.5, c + 3.5, c + 2.5, c + 1.5, c + 0.5);
				//将目标点map回原图
				__m256 x_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m00s), x_oris_r);
				__m256 y_oris = _mm256_add_ps(_mm256_mul_ps(inputxs, m10s), y_oris_r);
				//双线性插值
	/*			__m256 x_lows = _mm256_round_ps(x_oris, _MM_FROUND_TO_NEAREST_INT);
				__m256 y_lows = _mm256_round_ps(y_oris,_MM_FROUND_TO_NEAREST_INT);*/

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
				float x_lows_[8], y_lows_[8];
				_mm256_storeu_ps(x_lows_, x_lows);
				_mm256_storeu_ps(y_lows_, y_lows);
				//

				//float bsc_[8], asc_[8];
				//_mm256_storeu_ps(asc_, a);
				//_mm256_storeu_ps(bsc_, b);


				for (int i = 0; i < 8; i++) {
					int x_low = x_lows_[i];
					int y_low = y_lows_[i];
					//
					if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
						p1s[i] = 0;
						p2s[i] = 0;
						p3s[i] = 0;
						p4s[i] = 0;
						continue;
					}
					else {
						flag_warpAffine_mask[c + i] += 1;
					}
					//
					p1s[i] = ImageInputdata[y_low*ImageInputstep + x_low];
					p2s[i] = ImageInputdata[y_low*ImageInputstep + x_low + 1];
					p3s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
					p4s[i] = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];

					//float b_1 = 1 - bsc_[i];
					//float grayvalReal = (1 - asc_[i]) * (p1s[i] * bsc_[i] + p2s[i] * b_1) + asc_[i] * (p3s[i] * b_1 + p4s[i] * bsc_[i]);
					//CaliperGrayval2[c + i] += grayvalReal;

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
				__m256 CaliperGrayval2_data = _mm256_load_ps(CaliperGrayval2 + c);
				__m256 temp1 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p1, b), _mm256_mul_ps(p2, b_1)), a_1);
				__m256 temp2 = _mm256_mul_ps(_mm256_add_ps(_mm256_mul_ps(p4, b), _mm256_mul_ps(p3, b_1)), a);
				_mm256_store_ps(CaliperGrayval2 + c, _mm256_add_ps(_mm256_add_ps(temp1, temp2), CaliperGrayval2_data));
			}

			x_ori += (m00 * c);
			y_ori += (m10 * c);

			for (; c < int_MeasureLength1; c++) {
				//将目标点map回原图
				x_ori += m00;
				y_ori += m10;
				//【1】双线性插值
				int x_ori_floor = floor(x_ori);
				int y_ori_floor = floor(y_ori);
				int x_low = (x_ori - x_ori_floor > 0.4449) ? x_ori_floor : x_ori_floor - 1;
				int y_low = (y_ori - y_ori_floor > 0.4449) ? y_ori_floor : y_ori_floor - 1;
				float asc = abs(y_ori - y_low - 0.5);
				float bsc = abs(x_low - x_ori + 1.5);
				//
				if (x_low < 0 || y_low < 0 || x_low >= width - 1 || y_low >= height - 1) {
					continue;
				}
				else {
					flag_warpAffine_mask[c] += 1;
				}
				//
				float p1sc = ImageInputdata[y_low*ImageInputstep + x_low];
				float p2sc = ImageInputdata[y_low*ImageInputstep + x_low + 1];
				float p3sc = ImageInputdata[(y_low + 1)*ImageInputstep + +x_low + 1];
				float p4sc = ImageInputdata[(y_low + 1)*ImageInputstep + x_low];
				//
				float b_1 = 1 - bsc;
				//float b_1 = b_1s[c];
				float grayvalReal = (1 - asc) * (p1sc * bsc + p2sc * b_1) + asc * (p3sc * b_1 + p4sc * bsc);
				CaliperGrayval2[c] += grayvalReal;


			}
		}
	}


	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());





	//ProjectionFilteredValues.resize(int_MeasureLength1);
	//for (int i = 0; i < int_MeasureLength1; i++) {
	//	int tempfloor = floor(CaliperGrayval2[i]);
	//	if (CaliperGrayval2[i] - tempfloor > 0.4449) {
	//		ProjectionFilteredValues[i] = tempfloor + 1;
	//	}
	//	else {
	//		ProjectionFilteredValues[i] = tempfloor;
	//	}
	//}

	//cv::Mat ppp(1, int_MeasureLength1,CV_32FC1);
	//for (int i = 0; i < int_MeasureLength1; i++) {
	//	ppp.at<float>(0, i) = floor(CaliperGrayval2[i]);
	//}






	for (int c = 0; c < int_MeasureLength1; c++) {
		if (flag_warpAffine_mask[c] == 0) {
			CaliperGrayval2[c] = -1;
		}
		else {
			CaliperGrayval2[c] /= flag_warpAffine_mask[c];
		}
	}




	//【2】
	newStartIndex = -1;
	newEndIndex = -1;
	for (int i = 0; i < int_MeasureLength1; i++) {
		if (flag_warpAffine_mask[i] > 0) {
			newStartIndex = i;
			break;
		}
	}
	for (int i = int_MeasureLength1 - 1; i >= 0; i--) {
		if (flag_warpAffine_mask[i] > 0) {
			newEndIndex = i;
			break;
		}
	}
	//
	if (newStartIndex <= int_MeasureLength1) {
		for (int i = 0; i < newStartIndex; i++) {
			CaliperGrayval2[i] = CaliperGrayval2[newStartIndex];
		}
	}
	if (newEndIndex >= 0) {
		for (int i = newEndIndex; i < int_MeasureLength1; i++) {
			CaliperGrayval2[i] = CaliperGrayval2[newEndIndex];
		}
	}




	//【5】计算差分数据，记录投影数据和差分数据
	//[1]计算差分数据
	float *CaliperGrayval = (float *)calloc(int_MeasureLength1, sizeof(float));
	//
	int ksizetemp = m_dSigma / 2 * 2 + 1;   // m_dSigma * 2 + 1
	if (ksizetemp > int_MeasureLength1) {
		if (int_MeasureLength1 > 3) {
			filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal3_v, int_MeasureLength1);
		}
		else {
			for (int ab = 0; ab < int_MeasureLength1 - 1; ab++) {
				CaliperGrayval[ab] = CaliperGrayval2[ab + 1] - CaliperGrayval2[ab];
			}
		}
	}
	else if (int_MeasureLength1 > ksizetemp) {
		filter_1d(CaliperGrayval2, CaliperGrayval, this->kernal_v, int_MeasureLength1);
	}
	else {
		for (int ab = 0; ab < int_MeasureLength1 - 1; ab++) {
			CaliperGrayval[ab] = CaliperGrayval2[ab + 1] - CaliperGrayval2[ab];
		}
	}
	//[2]记录投影数据和差分数据
	ProjectionFilteredValues.resize(int_MeasureLength1);
	GradientValues.resize(int_MeasureLength1);
	for (int i = 0; i < int_MeasureLength1; i++) {
		//int tempfloor = floor(CaliperGrayval2[i]);
		//if (CaliperGrayval2[i] - tempfloor > 0.4449) {
		//	ProjectionFilteredValues[i] = tempfloor + 1;
		//}
		//else {
		//	ProjectionFilteredValues[i] = tempfloor;
		//}

		ProjectionFilteredValues[i] = CaliperGrayval2[i];
		GradientValues[i] = CaliperGrayval[i];
	}





	////调试代码：数据可视化
	//Mat projection(1, int_MeasureLength1,CV_8UC1);
	//Mat gradient(1, int_MeasureLength1, CV_32FC1);
	//for (int i = 0; i < int_MeasureLength1;i++) {
	//	projection.at<uchar>(0, i) = ProjectionFilteredValues[i];
	//	gradient.at<float>(0, i) = GradientValues[i];
	//}




	//【6】根据阈值和极性条件计算取点结果
	m_vEdgesResult.clear();
	int index_start = max(m_dSigma / 2 + 1, newStartIndex);
	int index_end = min(int_MeasureLength1 - (m_dSigma / 2 + 1), newEndIndex);
	//
	double m_pdStart_x = m_pdStart.x;
	double m_pdStart_y = m_pdStart.y;
	double sinangle = sin(dAngle);
	double cosangle = cos(dAngle);
	double dEdgex = 0, dEdgey = 0;
	//
	double angle111 = insmathobject.normalizeAngle(dAngle);
	bool tempflag = (abs(angle111 - halfPI) < 0.0001 || abs(angle111 + halfPI) < 0.0001);
	//
	if (traslation == Translationcaliper::Positive) {
		for (int i = index_start; i < index_end; i++)
		{
			if (CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] > CaliperGrayval[i - 1] && CaliperGrayval[i] > CaliperGrayval[i + 1]))
			{
				double vertexX;

				//[实现1]执行抛物线拟合
				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
				//fitQuadraticCurve(xs, ys, vertexX);
				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
				float a = -y1 + 2 * y2 - y3;
				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
				vertexX = -b / a;
				//
				if (tempflag) {
					dEdgex = m_pdStart_x;
					dEdgey = m_pdStart_y - sinangle * vertexX;
				}
				else {
					dEdgex = m_pdStart_x + cosangle * vertexX;
					dEdgey = m_dK * dEdgex + m_dB;
				}
				//
				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
				EdgeGradient_Posi.push_back(CaliperGrayval[i]);

			}
		}
	}
	else if (traslation == Translationcaliper::Negative) {
		for (int i = index_start; i < index_end; i++)
		{
			if (-CaliperGrayval[i] >= m_nThreshold && (CaliperGrayval[i] < CaliperGrayval[i - 1] && CaliperGrayval[i] < CaliperGrayval[i + 1]))
			{
				double vertexX;

				//[实现1]执行抛物线拟合
				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
				//fitQuadraticCurve(xs, ys, vertexX);
				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
				float a = -y1 + 2 * y2 - y3;
				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
				vertexX = -b / a;
				//
				if (tempflag) {
					dEdgex = m_pdStart_x;
					dEdgey = m_pdStart_y - sinangle * vertexX;
				}
				else {
					dEdgex = m_pdStart_x + cosangle * vertexX;
					dEdgey = m_dK * dEdgex + m_dB;
				}
				//
				EdgePoints_Nega.emplace_back(dEdgex, dEdgey);
				EdgeGradient_Nega.push_back(CaliperGrayval[i]);
			}
		}
	}
	else {
		for (int i = index_start; i < index_end; i++)
		{
			if (abs(CaliperGrayval[i]) >= m_nThreshold &&
				(abs(CaliperGrayval[i]) > abs(CaliperGrayval[i - 1]) && abs(CaliperGrayval[i]) > abs(CaliperGrayval[i + 1]))
				)
			{
				double vertexX;

				//[实现1]执行抛物线拟合
				//vector<double> xs = { double(i - 1) + 0.5,double(i) + 0.5,double(i + 1) + 0.5 }, ys = { CaliperGrayval[i - 1],CaliperGrayval[i],CaliperGrayval[i + 1] };
				//fitQuadraticCurve(xs, ys, vertexX);
				float y1 = CaliperGrayval[i - 1], y2 = CaliperGrayval[i], y3 = CaliperGrayval[i + 1];
				float a = -y1 + 2 * y2 - y3;
				float b = y1 * (i + 1) - y2 * (2 * i + 1) + y3 * i;
				vertexX = -b / a;
				//
				if (tempflag) {
					dEdgex = m_pdStart_x;
					dEdgey = m_pdStart_y - sinangle * vertexX;
				}
				else {
					dEdgex = m_pdStart_x + cosangle * vertexX;
					dEdgey = m_dK * dEdgex + m_dB;
				}
				//
				EdgePoints_Posi.emplace_back(dEdgex, dEdgey);
				EdgeGradient_Posi.push_back(CaliperGrayval[i]);
			}
		}
	}


	//
	//std::free(p1s);
	//std::free(p2s);
	//std::free(p3s);
	//std::free(p4s);
	//std::free(as);
	//std::free(bs);
	std::free(CaliperGrayval);
	std::free(CaliperGrayval2);
	std::free(flag_warpAffine_mask);

	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	return;

}

