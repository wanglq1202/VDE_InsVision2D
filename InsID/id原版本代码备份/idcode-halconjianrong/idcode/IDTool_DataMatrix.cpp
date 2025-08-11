#include "pch.h"
#include "IDTool.h"
#include "idassist.h"
//
#include "MatSource.h"
#include <zxing/LuminanceSource.h>
#include <zxing/common/Counted.h>
#include <zxing/Reader.h>
//
#include <zxing/common/GlobalHistogramBinarizer.h>
#include <zxing/DecodeHints.h>
#include <zxing/MultiFormatReader.h>
#include <zxing/oned/CodaBarReader.h>
#include <zxing/oned/Code39Reader.h>
#include <zxing/oned/Code93Reader.h>
#include <zxing/oned/Code128Reader.h>
#include <zxing/oned/Code128Reader.h>
#include <zxing/qrcode/QRCodeReader.h>
#include <zxing/datamatrix/DataMatrixReader.h>
//
#include <future>
#include <chrono>
#include <exception>
//
#include "HalconCpp.h"
using namespace HalconCpp;

std::string GetExeDirX64()
{
	char exePath[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, exePath, MAX_PATH);

	std::string pathStr(exePath);

	// 找到最后一个斜杠，得到exe所在目录
	size_t pos = pathStr.find_last_of("\\/");
	if (pos == std::string::npos)
		return "";

	std::string exeDir = pathStr.substr(0, pos);

	// 拼接x64子目录
	return exeDir + "\\x64";
}


bool isHalconDllLoadable(const std::string& dirPath) {
	std::vector<std::string> halconDlls = {
		"halcon.dll",
		"halconcpp.dll",
		"halconc.dll",
		"halconxl.dll"
	};

	std::string basePath = dirPath;
	if (!basePath.empty() && basePath.back() != '\\' && basePath.back() != '/') {
		basePath += "\\";
	}

	for (const auto& dllName : halconDlls) {
		std::string fullPath = basePath + dllName;
		HMODULE hMod = LoadLibraryA(fullPath.c_str());
		if (hMod) {
			FreeLibrary(hMod);
			return true;  // 成功加载任意一个DLL即返回true
		}
	}
	return false;
}

bool IsHalconLicensed()
{
	HTuple license_list;
	HalconCpp::GetSystemInfo("is_license_valid", &license_list);
	//
	if (license_list.Length() == 0 || license_list[0].S()=="false") {
		return false;
	}
	return true;
}

//【1】
IDTool_DataMatrix::IDTool_DataMatrix() {
	m_iMaxTime = 500;
	m_iNumMax = 10;
	//
	IfOpenHalcon = 0;
	//判断是否能加载halcondll
	bool flaghalcon = isHalconDllLoadable(GetExeDirX64());
	//判断有没有halcon授权
	if (flaghalcon) {
		flaghalcon = IsHalconLicensed();
		if (flaghalcon) {
			IfOpenHalcon = 1;
		}
	}
}




//【2】
IDTool_DataMatrix::IDTool_DataMatrix(double time, int numMax) {
	m_iMaxTime = time;
	m_iNumMax = numMax;
	//
	IfOpenHalcon = 0;
	//判断是否能加载halcondll
	bool flaghalcon = isHalconDllLoadable(GetExeDirX64());
	//判断有没有halcon授权
	if (flaghalcon) {
		flaghalcon = IsHalconLicensed();
		if (flaghalcon) {
			IfOpenHalcon = 1;
		}
	}
}



bool IDTool_DataMatrix::SetParameters(ParamNamesID param) {
	//
	IfOpenHalcon = 0;
	//判断是否能加载halcondll
	bool flaghalcon = isHalconDllLoadable(GetExeDirX64());
	//判断有没有halcon授权
	if (flaghalcon) {
		flaghalcon = IsHalconLicensed();
		if (flaghalcon) {
			IfOpenHalcon = 1;
		}
	}
	//
	//【公共参数】
	this->m_iNumMax = param.m_iNumMax_ID;
	this->m_iMaxTime = param.m_iMaxTime_ID;
	//【halcon特有参数】
	this->trained_id = "";  // 训练状态控制
	//
	this->module_size_min_id = param.paramsdatamatrix_h.module_size_min_ID;
	this->module_size_max_id = param.paramsdatamatrix_h.module_size_max_ID;
	this->quality_isoiec15415_aperture_size_id = param.paramsdatamatrix_h.quality_isoiec15415_aperture_size_ID;
	this->quality_isoiec15415_reflectance_reference_id = param.paramsdatamatrix_h.quality_isoiec15415_reflectance_reference_ID;
	this->symbol_cols_min_id = param.paramsdatamatrix_h.symbol_cols_min_ID;
	this->symbol_cols_max_id = param.paramsdatamatrix_h.symbol_cols_max_ID;
	this->symbol_rows_min_id = param.paramsdatamatrix_h.symbol_rows_min_ID;
	this->symbol_rows_max_id = param.paramsdatamatrix_h.symbol_rows_max_ID;
	this->symbol_size_min_id = param.paramsdatamatrix_h.symbol_size_min_ID;
	this->symbol_size_max_id = param.paramsdatamatrix_h.symbol_size_max_ID;
	this->slant_max_id = param.paramsdatamatrix_h.slant_max_ID;
	//
	this->qualityinfo_id = param.paramsdatamatrix_h.qualityinfo_ID;
	//
	if (param.paramsdatamatrix_h.polarity_ID == 0) {
		this->polarity_id = "dark_on_light";
	}
	else if (param.paramsdatamatrix_h.polarity_ID == 1) {
		this->polarity_id = "light_on_dark";
	}
	else {
		this->polarity_id = "any";
	}
	//
	if (param.paramsdatamatrix_h.mirrored_ID == 0) {
		this->mirrored_id = "no";
	}
	else if (param.paramsdatamatrix_h.mirrored_ID == 1) {
		this->mirrored_id = "yes";
	}
	else {
		this->mirrored_id = "any";
	}
	//
	if (param.paramsdatamatrix_h.symbol_shape_ID == 0) {
		this->symbol_shape_id = "rectangle";
	}
	else if (param.paramsdatamatrix_h.symbol_shape_ID == 1) {
		this->symbol_shape_id = "square";
	}
	else {
		this->symbol_shape_id = "any";
	}
	//
	if (param.paramsdatamatrix_h.strict_model_ID == 0) {
		this->strict_model_id = "yes";
	}
	else {
		this->strict_model_id = "no";
	}
	//
	if (param.paramsdatamatrix_h.default_parameters_ID == 0) {
		this->default_parameters_id = "standard_recognition";        //
	}
	else if (param.paramsdatamatrix_h.default_parameters_ID == 1) {
		this->default_parameters_id = "enhanced_recognition";
	}
	else {
		this->default_parameters_id = "maximum_recognition";    //maximum_recognition
	}
	//
	if (param.paramsdatamatrix_h.finder_pattern_tolerance_ID == 0) {
		this->finder_pattern_tolerance_id = "low";
	}
	else if (param.paramsdatamatrix_h.finder_pattern_tolerance_ID == 1) {
		this->finder_pattern_tolerance_id = "high";
	}
	else {
		this->finder_pattern_tolerance_id = "any";
	}
	//
	if (param.paramsdatamatrix_h.alternating_pattern_tolerance_ID == 0) {
		this->alternating_pattern_tolerance_id = "low";
	}
	else if (param.paramsdatamatrix_h.alternating_pattern_tolerance_ID == 1) {
		this->alternating_pattern_tolerance_id = "medium";
	}
	else {
		this->alternating_pattern_tolerance_id = "high";
	}
	//
	if (param.paramsdatamatrix_h.module_grid_ID == 0) {
		this->module_grid_id = "fixed";
	}
	else if (param.paramsdatamatrix_h.module_grid_ID == 1) {
		this->module_grid_id = "variable";
	}
	else {
		this->module_grid_id = "any";
	}
	//
	if (param.paramsdatamatrix_h.quality_isoiec15415_decode_algorithm_ID == 0) {
		this->quality_isoiec15415_decode_algorithm_id = "robust";
	}
	else {
		this->quality_isoiec15415_decode_algorithm_id = "reference";
	}
	//
	if (param.paramsdatamatrix_h.decoding_scheme_ID == 0) {
		this->decoding_scheme_id = "default";
	}
	else {
		this->decoding_scheme_id = "raw";
	}
	//
	if (param.paramsdatamatrix_h.candidate_selection_ID == 0) {
		this->candidate_selection_id = "default";
	}
	else {
		this->candidate_selection_id = "extensive";
	}
	return true;
}





string DMCodeDecode(cv::Mat rectDMCodeGray, vector<cv::Point>& boundingbox)
{
	boundingbox.clear();
	std::string str;
	try
	{
		zxing::Ref<zxing::LuminanceSource> sourceImg = MatSource::create(rectDMCodeGray);
		zxing::Ref<zxing::Reader> reader;
		reader.reset(new zxing::datamatrix::DataMatrixReader);
		zxing::Ref<zxing::Binarizer> binarizer(new zxing::GlobalHistogramBinarizer(sourceImg));
		zxing::Ref<zxing::BinaryBitmap> bitmap(new zxing::BinaryBitmap(binarizer));
		zxing::Ref<zxing::Result> result(reader->decode(bitmap, zxing::DecodeHints(zxing::DecodeHints::DATA_MATRIX_HINT)));
		str = result->getText()->getText();
		//
		for (int i = 0; i < result->getResultPoints()->size(); i++) {
			boundingbox.emplace_back(result->getResultPoints()[i]->getX(), result->getResultPoints()[i]->getY());
		}
	}
	catch (...)
	{
		str = "";
	}
	return str;
}



std::vector<cv::Point> points_RotatedRect_int(cv::RotatedRect rect) {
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



bool IDTool_DataMatrix::Run() {
	if (this->IfOpenHalcon==0) {
		//调用ins解码
		return Run_ins();
	}
	else {
		//调用halcon解码
		return Run_hev();
	}
}









////////////////////////Ins读码

bool IDTool_DataMatrix::Run_ins() {
	m_iMaxTime /= 4;
	//【无roi】
	this->Text.clear();
	this->Locates.clear();
	this->PPMs.clear();
	//


	start = static_cast<double>(cv::getTickCount());


	//
	cv::Mat imageinput;
	if (this->ImageInput.channels() == 1) {
		cvtColor(this->ImageInput, imageinput, cv::COLOR_GRAY2RGB);
	}
	else {
		imageinput = this->ImageInput.clone();    //
	}
	//

	if (this->flagMask != 0) {
		imageinput = imageinput(this->maskrect.Trans()).clone();
	}
	if (imageinput.cols == 0 || imageinput.rows == 0) {
		return false;
	}


	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	//【第一遍读码-1】
	DmtxImage *img;
	img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
	DmtxDecode *dec = dmtxDecodeCreate(img, 1);


	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());

	//
	DmtxTime beginTime = dmtxTimeNow();	//获得当前时间
	DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
	for (;;) {
		if (img != nullptr && dec != nullptr) {


			start = static_cast<double>(cv::getTickCount());



			DmtxMessage*msg = nullptr;
			DmtxRegion* reg = nullptr;
			reg = dmtxRegionFindNext(dec, &stopTime);


			time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());


			if (reg != nullptr) {
				msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
				if (msg != NULL) {
					this->Text.push_back((char*)msg->output);
					this->PPMs.push_back(-1);
					//构建码的定位框
					int width = imageinput.cols;
					int height = imageinput.rows;
					//
					cv::Point2f ptt(reg->topLoc.X, reg->topLoc.Y);
					cv::Point2f prr(reg->rightLoc.X, reg->rightLoc.Y);
					cv::Point2f pbb(reg->bottomLoc.X, reg->bottomLoc.Y);
					cv::Point2f pll(reg->leftLoc.X, reg->leftLoc.Y);
					//
					InsLine linet = InsLine(ptt, DEG2RAD(reg->topAngle));
					InsLine liner = InsLine(prr, DEG2RAD(reg->rightAngle));
					InsLine lineb = InsLine(pbb, DEG2RAD(reg->bottomAngle));
					InsLine linel = InsLine(pll, DEG2RAD(reg->leftAngle));
					//
					int numpoints; double temp;
					cv::Point2d ptl, ptr, pbl, pbr;
					//
					insmathobject.IntersectLineLine(linet, linel, numpoints, ptl.x, ptl.y, temp);
					insmathobject.IntersectLineLine(linet, liner, numpoints, ptr.x, ptr.y, temp);
					insmathobject.IntersectLineLine(lineb, linel, numpoints, pbl.x, pbl.y, temp);
					insmathobject.IntersectLineLine(lineb, liner, numpoints, pbr.x, pbr.y, temp);
					//
					ptl.y = height - ptl.y;
					ptr.y = height - ptr.y;
					pbl.y = height - pbl.y;
					pbr.y = height - pbr.y;
					//
					vector<cv::Point2f> points = { ptl, ptr, pbl, pbr };
					this->Locates.push_back(cv::minAreaRect(points));
					//
					if (this->Locates.size() == m_iNumMax) {
						break;
					}
				}
			}
			else {
				//Text.push_back("unrecognizable");
				break;
			}





			time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			start = static_cast<double>(cv::getTickCount());




			dmtxRegionDestroy(&reg);
			dmtxMessageDestroy(&msg);
		}
		else {
			break;
		}
	}
	//
	dmtxImageDestroy(&img);
	dmtxDecodeDestroy(&dec);


	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());


	//【第一遍读码-2】
	if(this->Text.size()<this->m_iNumMax)
	{
		cv::flip(imageinput, imageinput, 0);
		DmtxImage *img;
		img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
		DmtxDecode *dec = dmtxDecodeCreate(img, 1);
		//
		DmtxTime beginTime = dmtxTimeNow();	//获得当前时间
		DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
		for (;;) {
			if (img != nullptr && dec != nullptr) {
				DmtxMessage*msg = nullptr;
				DmtxRegion* reg = nullptr;
				reg = dmtxRegionFindNext(dec, &stopTime);
				if (reg != nullptr) {
					msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
					if (msg != NULL) {
						this->Text.push_back((char*)msg->output);
						this->PPMs.push_back(-1);
						//构建码的定位框
						int width = imageinput.cols;
						int height = imageinput.rows;
						//
						cv::Point2f ptt(reg->topLoc.X, reg->topLoc.Y);
						cv::Point2f prr(reg->rightLoc.X, reg->rightLoc.Y);
						cv::Point2f pbb(reg->bottomLoc.X, reg->bottomLoc.Y);
						cv::Point2f pll(reg->leftLoc.X, reg->leftLoc.Y);

						InsLine linet = InsLine(ptt, DEG2RAD(reg->topAngle));
						InsLine liner = InsLine(prr, DEG2RAD(reg->rightAngle));
						InsLine lineb = InsLine(pbb, DEG2RAD(reg->bottomAngle));
						InsLine linel = InsLine(pll, DEG2RAD(reg->leftAngle));


						int numpoints; double temp;
						cv::Point2d ptl, ptr, pbl, pbr;


						insmathobject.IntersectLineLine(linet, linel, numpoints, ptl.x, ptl.y, temp);
						insmathobject.IntersectLineLine(linet, liner, numpoints, ptr.x, ptr.y, temp);
						insmathobject.IntersectLineLine(lineb, linel, numpoints, pbl.x, pbl.y, temp);
						insmathobject.IntersectLineLine(lineb, liner, numpoints, pbr.x, pbr.y, temp);




						vector<cv::Point2f> points = { ptl, ptr, pbl, pbr };
						this->Locates.push_back(cv::minAreaRect(points));

						if (this->Locates.size() == m_iNumMax) {
							break;
						}
					}
				}
				else {
					//Text.push_back("unrecognizable");
					break;
				}
				dmtxRegionDestroy(&reg);
				dmtxMessageDestroy(&msg);
			}
			else {
				break;
			}
		}
		//
		dmtxImageDestroy(&img);
		dmtxDecodeDestroy(&dec);
	}




	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【第一遍读码-4】
	if (this->Text.size() < this->m_iNumMax)
	{
		cv::flip(imageinput, imageinput, -1);
		DmtxImage *img;
		img = dmtxImageCreate(imageinput.data, imageinput.cols, imageinput.rows, DmtxPack24bppRGB);
		DmtxDecode *dec = dmtxDecodeCreate(img, 1);
		//
		DmtxTime beginTime = dmtxTimeNow();	//获得当前时间
		DmtxTime stopTime = dmtxTimeAdd(beginTime, m_iMaxTime);
		for (;;) {
			if (img != nullptr && dec != nullptr) {
				DmtxMessage*msg = nullptr;
				DmtxRegion* reg = nullptr;
				reg = dmtxRegionFindNext(dec, &stopTime);
				if (reg != nullptr) {
					msg = dmtxDecodeMatrixRegion(dec, reg, DmtxUndefined);
					if (msg != NULL) {
						this->Text.push_back((char*)msg->output);
						this->PPMs.push_back(-1);
						//构建码的定位框
						int width = imageinput.cols;
						int height = imageinput.rows;
						//
						cv::Point2f ptt(reg->topLoc.X, reg->topLoc.Y);
						cv::Point2f prr(reg->rightLoc.X, reg->rightLoc.Y);
						cv::Point2f pbb(reg->bottomLoc.X, reg->bottomLoc.Y);
						cv::Point2f pll(reg->leftLoc.X, reg->leftLoc.Y);

						InsLine linet = InsLine(ptt, DEG2RAD(reg->topAngle));
						InsLine liner = InsLine(prr, DEG2RAD(reg->rightAngle));
						InsLine lineb = InsLine(pbb, DEG2RAD(reg->bottomAngle));
						InsLine linel = InsLine(pll, DEG2RAD(reg->leftAngle));


						int numpoints; double temp;
						cv::Point2d ptl, ptr, pbl, pbr;


						insmathobject.IntersectLineLine(linet, linel, numpoints, ptl.x, ptl.y, temp);
						insmathobject.IntersectLineLine(linet, liner, numpoints, ptr.x, ptr.y, temp);
						insmathobject.IntersectLineLine(lineb, linel, numpoints, pbl.x, pbl.y, temp);
						insmathobject.IntersectLineLine(lineb, liner, numpoints, pbr.x, pbr.y, temp);
						ptl.x = width - ptl.x;
						ptr.x = width - ptr.x;
						pbl.x = width - pbl.x;
						pbr.x = width - pbr.x;
						ptl.y = height - ptl.y;
						ptr.y = height - ptr.y;
						pbl.y = height - pbl.y;
						pbr.y = height - pbr.y;


						vector<cv::Point2f> points = { ptl, ptr, pbl, pbr };
						this->Locates.push_back(cv::minAreaRect(points));

						if (this->Locates.size() == m_iNumMax) {
							break;
						}
					}
				}
				else {
					//Text.push_back("unrecognizable");
					break;
				}
				dmtxRegionDestroy(&reg);
				dmtxMessageDestroy(&msg);
			}
			else {
				break;
			}
		}
		//
		dmtxImageDestroy(&img);
		dmtxDecodeDestroy(&dec);
	}




	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




//【非极大值抑制】
	int CadidateAmount = this->Locates.size();
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;                              //        未做任何旋转的模板尺寸
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			cv::Point2f Center1 = this->Locates[Y].center;
			float Angle1 = -this->Locates[Y].angle * PI / 180.0f;                        //        在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			for (int X = 0; X < ValidAmountT; X++)
			{
				cv::Point2f Center2 = this->Locates[X].center;
				float Angle2 = -this->Locates[X].angle * PI / 180.0f;
				//计算任意两个多边形的重叠面积
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(this->Locates[Y].size.width), (int)(this->Locates[Y].size.height), Angle1,
					Center2, (int)(this->Locates[X].size.width), (int)(this->Locates[X].size.height), Angle2);

				// IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = this->Locates[Y].size.width * this->Locates[Y].size.height + this->Locates[X].size.width * this->Locates[X].size.height - OverlapArea;
				if (OverlapArea > UnionArea * 0.5 ||
					insmathobject.distancepointpoint(Center1.x, Center1.y, Center2.x, Center2.y) < 0.5*min(min(this->Locates[Y].size.width, this->Locates[Y].size.height), min(this->Locates[X].size.width, this->Locates[X].size.height)))
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				this->Text[ValidAmountT] = this->Text[Y];
				this->Locates[ValidAmountT] = this->Locates[Y];
				this->PPMs[ValidAmountT] = this->PPMs[Y];
				//
				ValidAmountT++;
			}
		}
		CadidateAmount = ValidAmountT;
	}
	//CadidateAmount
	this->Text.erase(this->Text.begin() + CadidateAmount, this->Text.end());
	this->Locates.erase(this->Locates.begin() + CadidateAmount, this->Locates.end());
	this->PPMs.erase(this->PPMs.begin() + CadidateAmount, this->PPMs.end());
	//
	for (int i = 0; i < this->Locates.size(); i++) {
		this->Locates[i].center.x += this->offsetMaskCut_x;
		this->Locates[i].center.y += this->offsetMaskCut_y;

	}







	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	return true;
}







////////////////////////halcon读码


bool ConvertCVMatToHObject(const cv::Mat& matImage, HObject& hoImage) {
	if (matImage.empty() || matImage.type() != CV_8UC1) {
		return false;
	}
	cv::Mat temp = matImage.isContinuous() ? matImage : matImage.clone();
	GenImage1(&hoImage, "byte", temp.cols, temp.rows, (Hlong)(temp.data));
	return true;
}



bool ConvertHObjectToCVMat(const HObject& hoImage, cv::Mat& matImage)
{
	HTuple htCh;
	HString cType;
	CountChannels(hoImage, &htCh);
	Hlong wid = 0;
	Hlong hgt = 0;
	if (htCh[0].I() == 1)
	{
		HImage hImg(hoImage);
		void* ptr = hImg.GetImagePointer1(&cType, &wid, &hgt);//GetImagePointer1(Hobj, &ptr, &cType, &wid, &hgt);
		int W = wid;
		int H = hgt;
		matImage.create(H, W, CV_8UC1);
		unsigned char* pdata = static_cast<unsigned char*>(ptr);
		memcpy(matImage.data, pdata, W * H);
		return true;
	}
	else {
		return false;
	}
}



bool IDTool_DataMatrix::Run_hev() {
	HTuple hv_DataMatrixHandle;
	CreateDataCode2dModel("Data Matrix ECC 200", HTuple(), HTuple(), &hv_DataMatrixHandle);
	//
	SetDataCode2dParam(hv_DataMatrixHandle, "polarity", HTuple(polarity_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "mirrored", HTuple(mirrored_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "symbol_shape", HTuple(symbol_shape_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "strict_model", HTuple(strict_model_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "default_parameters", HTuple(default_parameters_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "finder_pattern_tolerance", HTuple(finder_pattern_tolerance_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "alternating_pattern_tolerance", HTuple(alternating_pattern_tolerance_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "module_grid", HTuple(module_grid_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_decode_algorithm", HTuple(quality_isoiec15415_decode_algorithm_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "decoding_scheme", HTuple(decoding_scheme_id.c_str()));
	SetDataCode2dParam(hv_DataMatrixHandle, "candidate_selection", HTuple(candidate_selection_id.c_str()));
	//
	SetDataCode2dParam(hv_DataMatrixHandle, "module_size_min", HTuple(module_size_min_id));
	SetDataCode2dParam(hv_DataMatrixHandle, "module_size_max", HTuple(module_size_max_id));
	SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_aperture_size", HTuple(quality_isoiec15415_aperture_size_id));
	SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_reflectance_reference", HTuple(quality_isoiec15415_reflectance_reference_id));
	SetDataCode2dParam(hv_DataMatrixHandle, "slant_max", HTuple(slant_max_id));
	SetDataCode2dParam(hv_DataMatrixHandle, "timeout", HTuple(this->m_iMaxTime));
	//
	this->Text.clear();
	this->Locates.clear();
	this->PPMs.clear();
	//
	this->Mirroreds.clear();
	this->Polaritys.clear();
	//
	this->quality_isoiec15415.clear();
	this->quality_isoiec15415_values.clear();
	this->quality_semi_t10_values.clear();
	this->quality_aimdpm_1_2006.clear();
	this->quality_aimdpm_1_2006_values.clear();
	//处理roi
	cv::Mat inputimage;
	int offset_x = 0;
	int offset_y = 0;
	//
	if (this->flagMask == 0) {
		inputimage = this->ImageInput;
	}
	else {
		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;
		//
		inputimage = cv::Mat(heightcut, widthcut, CV_8UC1);
		//
		for (int r = 0; r < heightcut; r++) {
			uchar* datasrc = this->ImageInput.data + int(r + this->maskrect.y) * this->ImageInput.step;
			uchar* datasrccut = inputimage.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i*)(datasrc + (int)this->offsetMaskCut_x + c));
				_mm_storeu_si128((__m128i*)(datasrccut + c), p1aL_input);
			}
			for (; c < widthcut; c++) {
				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
			}
		}
		//
		offset_x = this->offsetMaskCut_x;
		offset_y = this->offsetMaskCut_y;
	}
	//图像转成halcon格式
	HObject hevImage;
	int flag = ConvertCVMatToHObject(inputimage, hevImage);
	//
	//// zhangyuantest:hobject转回mat，看下图像有没有出错
	//cv::Mat testimage;
	//bool ff = ConvertHObjectToCVMat(hevImage, testimage);

	// 
	//查找所有DataMatrix码
	HObject  ho_SymbolXLDs;
	HTuple   hv_ResultHandles, hv_DecodedDataStrings;
	try {
		FindDataCode2d(hevImage, &ho_SymbolXLDs, hv_DataMatrixHandle, "stop_after_result_num", this->m_iNumMax, &hv_ResultHandles, &hv_DecodedDataStrings);
	}
	catch (...) {
		ClearDataCode2dModel(hv_DataMatrixHandle);
		return false;
	}
	//获取码质量信息
	HTuple hv_i;
	//
	HTuple resultsize = (hv_DecodedDataStrings.TupleLength()) - 1;
	HTuple step_val35 = 1;
	//
	int count = resultsize.I();
	if (count == -1) {
		cout << "wait" << endl;
		//////
		//ClearDataCode2dModel(hv_DataMatrixHandle);
		//CreateDataCode2dModel("Data Matrix ECC 200", HTuple(), HTuple(), &hv_DataMatrixHandle);
		////
		//SetDataCode2dParam(hv_DataMatrixHandle, "polarity", HTuple(polarity_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "mirrored", HTuple(mirrored_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "symbol_shape", HTuple(symbol_shape_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "strict_model", HTuple(strict_model_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "default_parameters", HTuple(default_parameters_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "finder_pattern_tolerance", HTuple(finder_pattern_tolerance_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "alternating_pattern_tolerance", HTuple(alternating_pattern_tolerance_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "module_grid", HTuple(module_grid_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_decode_algorithm", HTuple(quality_isoiec15415_decode_algorithm_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "decoding_scheme", HTuple(decoding_scheme_id.c_str()));
		//SetDataCode2dParam(hv_DataMatrixHandle, "candidate_selection", HTuple(candidate_selection_id.c_str()));
		////
		//SetDataCode2dParam(hv_DataMatrixHandle, "module_size_min", HTuple(module_size_min_id));
		//SetDataCode2dParam(hv_DataMatrixHandle, "module_size_max", HTuple(module_size_max_id));
		//SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_aperture_size", HTuple(quality_isoiec15415_aperture_size_id));
		//SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_reflectance_reference", HTuple(quality_isoiec15415_reflectance_reference_id));
		//SetDataCode2dParam(hv_DataMatrixHandle, "slant_max", HTuple(slant_max_id));
		//SetDataCode2dParam(hv_DataMatrixHandle, "timeout", HTuple(HTuple(this->m_iMaxTime * 5)));
		//try {
		//	FindDataCode2d(hevImage, &ho_SymbolXLDs, hv_DataMatrixHandle, "stop_after_result_num", this->m_iNumMax, &hv_ResultHandles, &hv_DecodedDataStrings);
		//}
		//catch (...) {
		//	ClearDataCode2dModel(hv_DataMatrixHandle);
		//	return false;
		//}
		//resultsize = (hv_DecodedDataStrings.TupleLength()) - 1;
		//count = resultsize.I();
		////
		//if (count == -1) {
		//	//
		//	ClearDataCode2dModel(hv_DataMatrixHandle);
		//	CreateDataCode2dModel("Data Matrix ECC 200", HTuple(), HTuple(), &hv_DataMatrixHandle);
		//	//
		//	SetDataCode2dParam(hv_DataMatrixHandle, "polarity", HTuple(polarity_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "mirrored", HTuple(mirrored_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "symbol_shape", HTuple(symbol_shape_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "strict_model", HTuple(strict_model_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "default_parameters", HTuple(default_parameters_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "finder_pattern_tolerance", HTuple(finder_pattern_tolerance_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "alternating_pattern_tolerance", HTuple(alternating_pattern_tolerance_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "module_grid", HTuple(module_grid_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_decode_algorithm", HTuple(quality_isoiec15415_decode_algorithm_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "decoding_scheme", HTuple(decoding_scheme_id.c_str()));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "candidate_selection", HTuple(candidate_selection_id.c_str()));
		//	//
		//	SetDataCode2dParam(hv_DataMatrixHandle, "module_size_min", HTuple(module_size_min_id));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "module_size_max", HTuple(module_size_max_id));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_aperture_size", HTuple(quality_isoiec15415_aperture_size_id));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "quality_isoiec15415_reflectance_reference", HTuple(quality_isoiec15415_reflectance_reference_id));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "slant_max", HTuple(slant_max_id));
		//	SetDataCode2dParam(hv_DataMatrixHandle, "timeout", HTuple(-1));
		//	try {
		//		FindDataCode2d(hevImage, &ho_SymbolXLDs, hv_DataMatrixHandle, "stop_after_result_num", this->nummax_id, &hv_ResultHandles, &hv_DecodedDataStrings);
		//	}
		//	catch (...) {
		//		ClearDataCode2dModel(hv_DataMatrixHandle);
		//		return false;
		//	}
		//	resultsize = (hv_DecodedDataStrings.TupleLength()) - 1;
		//}

	}
	//WriteLog(to_string(resultsize.I()));
	//
	HObject ho_CurrentSymbol;
	for (hv_i = 0; hv_i.Continue(resultsize, step_val35); hv_i += step_val35)
	{
		//【1】字符串信息
		this->Text.push_back(hv_DecodedDataStrings[hv_i].S().Text());
		//【2】计算外接矩形信息
		SelectObj(ho_SymbolXLDs, &ho_CurrentSymbol, hv_i + 1);
		HTuple hv_Row, hv_Column, hv_Phi, hv_Length1, hv_Length2;
		SmallestRectangle2Xld(ho_CurrentSymbol, &hv_Row, &hv_Column, &hv_Phi, &hv_Length1, &hv_Length2);
		double row = hv_Row.D();
		double col = hv_Column.D();
		double phi = hv_Phi.D();  // 单位是弧度
		double len1 = hv_Length1.D();  // 半长轴
		double len2 = hv_Length2.D();  // 半短轴
		float angle_deg = static_cast<float>(phi * 180.0 / CV_PI);
		cv::Size2f size;
		if (len1 > len2) {
			size = cv::Size2f(static_cast<float>(len1 * 2), static_cast<float>(len2 * 2));
		}
		else {
			size = cv::Size2f(static_cast<float>(len2 * 2), static_cast<float>(len1 * 2));
			angle_deg += 90.0f;  // OpenCV 中长边必须是 width，否则角度需要调整
		}
		cv::RotatedRect rotatedRect(cv::Point2f(static_cast<float>(col + offset_x), static_cast<float>(row + offset_y)), size, angle_deg);
		this->Locates.push_back(rotatedRect);
		//【3】其他信息
		SelectObj(ho_SymbolXLDs, &ho_CurrentSymbol, hv_i + 1);
		//[1]方向与极性
		HTuple hv_Mirrored, hv_Polarity;
		try {
			GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "mirrored", &hv_Mirrored);
			GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "polarity", &hv_Polarity);
		}
		catch (...) {
			this->Text.clear();
			this->Locates.clear();
			this->PPMs.clear();
			//
			this->Mirroreds.clear();
			this->Polaritys.clear();
			//
			this->quality_isoiec15415.clear();
			this->quality_isoiec15415_values.clear();
			this->quality_semi_t10_values.clear();
			this->quality_aimdpm_1_2006.clear();
			this->quality_aimdpm_1_2006_values.clear();
			//
			ClearDataCode2dModel(hv_DataMatrixHandle);
			return false;
		}
		//
		if (0 != (int(hv_Mirrored == HTuple("yes"))))
		{
			this->Mirroreds.push_back(1);
		}
		else
		{
			this->Mirroreds.push_back(0);
		}
		//
		if (0 != (int(hv_Polarity == HTuple("dark_on_light"))))
		{
			this->Polaritys.push_back(0);
		}
		else
		{
			this->Polaritys.push_back(1);
		}
		//[2]质量信息
		HTuple hv_ISO15415Grades, hv_ISO15415Values, hv_SemiT10Values, hv_AIMDPMGrades, hv_AIMDPMValues;
		if (this->qualityinfo_id == 1) {
			//ISO/IEC 15415标准
			try {
				GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "quality_isoiec15415",
					&hv_ISO15415Grades);
				GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "quality_isoiec15415_values",
					&hv_ISO15415Values);
			}
			catch (...) {
				this->Text.clear();
				this->Locates.clear();
				this->PPMs.clear();
				//
				this->Mirroreds.clear();
				this->Polaritys.clear();
				//
				this->quality_isoiec15415.clear();
				this->quality_isoiec15415_values.clear();
				this->quality_semi_t10_values.clear();
				this->quality_aimdpm_1_2006.clear();
				this->quality_aimdpm_1_2006_values.clear();
				//
				ClearDataCode2dModel(hv_DataMatrixHandle);
				return false;
			}
			//
			vector<float> quality_isoiec15415_t;
			vector<float> quality_isoiec15415_values_t;
			for (int a = 0; a < 12; a++) {
				quality_isoiec15415_t.push_back(hv_ISO15415Grades[a].D());
				if (a == 0 || a == 2 || a == 3 || a == 4 || a == 8) {
					quality_isoiec15415_values_t.push_back(-1);
				}
				else {
					quality_isoiec15415_values_t.push_back(hv_ISO15415Values[a].D());
				}
			}
			this->quality_isoiec15415.push_back(quality_isoiec15415_t);
			this->quality_isoiec15415_values.push_back(quality_isoiec15415_values_t);
		}
		else if (this->qualityinfo_id == 2) {
			try {
				//SEMI T10标准
				GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "quality_semi_t10_values", &hv_SemiT10Values);
			}
			catch (...) {
				this->Text.clear();
				this->Locates.clear();
				this->PPMs.clear();
				//
				this->Mirroreds.clear();
				this->Polaritys.clear();
				//
				this->quality_isoiec15415.clear();
				this->quality_isoiec15415_values.clear();
				this->quality_semi_t10_values.clear();
				this->quality_aimdpm_1_2006.clear();
				this->quality_aimdpm_1_2006_values.clear();
				//
				ClearDataCode2dModel(hv_DataMatrixHandle);
				return false;
			}
			//
			vector<float> quality_semi_t10_values_t;
			for (int a = 0; a < 21; a++) {
				quality_semi_t10_values_t.push_back(hv_SemiT10Values[a].D());
			}
			this->quality_semi_t10_values.push_back(quality_semi_t10_values_t);
		}
		else  if (this->qualityinfo_id == 3) {
			//AIM DPM标准
			try {
				GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "quality_aimdpm_1_2006",
					&hv_AIMDPMGrades);
				GetDataCode2dResults(hv_DataMatrixHandle, HTuple(hv_ResultHandles[hv_i]), "quality_aimdpm_1_2006_values",
					&hv_AIMDPMValues);
			}
			catch (...) {
				this->Text.clear();
				this->Locates.clear();
				this->PPMs.clear();
				//
				this->Mirroreds.clear();
				this->Polaritys.clear();
				//
				this->quality_isoiec15415.clear();
				this->quality_isoiec15415_values.clear();
				this->quality_semi_t10_values.clear();
				this->quality_aimdpm_1_2006.clear();
				this->quality_aimdpm_1_2006_values.clear();
				//
				ClearDataCode2dModel(hv_DataMatrixHandle);
				return false;
			}
			//
			vector<float> quality_aimdpm_1_2006_t;
			vector<float> quality_aimdpm_1_2006_values_t;
			for (int a = 0; a < 13; a++) {
				quality_aimdpm_1_2006_t.push_back(hv_AIMDPMGrades[a].D());
				if (a == 0 || a == 2 || a == 3 || a == 4 || a == 9) {
					quality_aimdpm_1_2006_values_t.push_back(-1);
				}
				else {
					quality_aimdpm_1_2006_values_t.push_back(hv_AIMDPMValues[a].D());
				}
			}
			this->quality_aimdpm_1_2006.push_back(quality_aimdpm_1_2006_t);
			this->quality_aimdpm_1_2006_values.push_back(quality_aimdpm_1_2006_values_t);
		}
		//[3]ppm
		this->PPMs.push_back(-1);
	}


	ClearDataCode2dModel(hv_DataMatrixHandle);
	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	return true;
}
