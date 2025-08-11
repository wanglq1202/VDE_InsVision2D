#include"pch.h"
#include"IDTool.h"
#include <locale>
#include <codecvt> 
#include"LicenseChecker.h"

#define _CRT_SECURE_NO_WARNINGS
#include <wchar.h>
#define _CRT_SECURE_NO_WARNINGS
#include <cstdlib>

#ifdef INSID_EXPORTS;	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API __declspec(dllimport)  // 同上
#endif


wchar_t* stringToWChar(const std::string& str) {
	// 1. 计算宽字符数组所需的大小 (+1 用于 '\0')
	size_t len = str.size() + 1;
	// 2. 动态分配 wchar_t 数组
	wchar_t* wstr = new wchar_t[len];

	// 3. 使用 mbstowcs() 将 std::string 转换为 wchar_t*
	std::mbstowcs(wstr, str.c_str(), len);

	return wstr;
}


//QR
//"D:\\2-InsTools-editor\\vision_blob\\MainForm\\bin\\x64\\Debug\\WechatQrCode\\"
extern "C" DLL_API RUNTYPE CreateQrCodeInstance(IDTool_QrCode *& qrcodetool, char* path_char) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	string path(path_char);
	qrcodetool = new IDTool_QrCode(path);
	//
	return res;
}



extern "C" DLL_API  void DestroyQrCodeInstance(IDTool_QrCode *qrcodetool) {
	if (qrcodetool != NULL)
		delete qrcodetool;
}



extern "C" DLL_API  bool SetImageQrCode(IDTool_QrCode *qrcodetool, unsigned char * data, int width, int height, int stride, int channels) {
	if (channels == 1) {
		qrcodetool->ImageInput = cv::Mat(height, width, CV_8UC1, data, stride);
		return true;
	}
	else if (channels == 3) {
		qrcodetool->ImageInput = cv::Mat(height, width, CV_8UC3, data,stride);
		return true;
	}
	return false;
}


extern "C" DLL_API  int RunIDTool_QrCode(IDTool_QrCode *qrcodetool, IDResults& result) {
	if (qrcodetool->Run()) {
		result.numResults = qrcodetool->Text.size();
		result.IDResult = new IDResult[qrcodetool->Text.size()];
		//
		for (int i = 0; i < result.numResults; i++) {

			//const std::string& textStr = qrcodetool->Text[i];
			//result.IDResult[i].Text = new char[textStr.size() + 1];  // +1 用于结尾的 '\0'
			//std::strcpy(const_cast<char*>(result.IDResult[i].Text), textStr.c_str());  // 复制字符串

			std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
			std::wstring wstr = converter.from_bytes(qrcodetool->Text[i]);
			size_t len = wstr.size() + 1;
			result.IDResult[i].Text = new wchar_t[len];
			std::wcscpy(result.IDResult[i].Text, wstr.c_str());

			//
			result.IDResult[i].PPM = qrcodetool->PPMs[i];
			result.IDResult[i].id = i;
			result.IDResult[i].Locate.CenterX = qrcodetool->Locates[i].center.x;
			result.IDResult[i].Locate.CenterY = qrcodetool->Locates[i].center.y;
			result.IDResult[i].Locate.SideXLength = qrcodetool->Locates[i].size.width;
			result.IDResult[i].Locate.SideYLength = qrcodetool->Locates[i].size.height;
			result.IDResult[i].Locate.Rotation = DEG2RAD(qrcodetool->Locates[i].angle);
			//【halcon读datamatrix相关结果置为空】
			result.IDResult[i].Mirrored = -1;
			result.IDResult[i].Polarity = -1;
			result.IDResult[i].quality_isoiec15415_num = 0;
			result.IDResult[i].quality_isoiec15415_values_num = 0;
			result.IDResult[i].quality_semi_t10_values_num = 0;
			result.IDResult[i].quality_aimdpm_1_2006_num = 0;
			result.IDResult[i].quality_aimdpm_1_2006_values_num = 0;
		}
		return result.numResults;
	}
	else {
		result.numResults = 0;
		return 0;
	}
}




extern "C" DLL_API  int RunIDTool_forcheckboard_QrCode(IDTool_QrCode *qrcodetool, IDResultCheckboards& result) {
	if (qrcodetool->Run_forcheckboard()) {
		result.numResults = qrcodetool->Text.size();
		result.IDResult = new IDResultCheckboard[qrcodetool->Text.size()];
		//
		for (int i = 0; i < result.numResults; i++) {

			std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
			std::wstring wstr = converter.from_bytes(qrcodetool->Text[i]);
			size_t len = wstr.size() + 1;
			result.IDResult[i].Text = new wchar_t[len];
			std::wcscpy(result.IDResult[i].Text, wstr.c_str());

			//
			result.IDResult[i].PPM = qrcodetool->PPMs[i];
			result.IDResult[i].id = i;
			result.IDResult[i].Locate.CenterX = qrcodetool->Locates[i].center.x;
			result.IDResult[i].Locate.CenterY = qrcodetool->Locates[i].center.y;
			result.IDResult[i].Locate.SideXLength = qrcodetool->Locates[i].size.width;
			result.IDResult[i].Locate.SideYLength = qrcodetool->Locates[i].size.height;
			result.IDResult[i].Locate.Rotation = DEG2RAD(qrcodetool->Locates[i].angle);
			//
			result.IDResult[i].point_tl_x = qrcodetool->LocatePointss[i][0].x;
			result.IDResult[i].point_tl_y = qrcodetool->LocatePointss[i][0].y;
			result.IDResult[i].point_tr_x = qrcodetool->LocatePointss[i][1].x;
			result.IDResult[i].point_tr_y = qrcodetool->LocatePointss[i][1].y;
			result.IDResult[i].point_br_x = qrcodetool->LocatePointss[i][2].x;
			result.IDResult[i].point_br_y = qrcodetool->LocatePointss[i][2].y;
			result.IDResult[i].point_bl_x = qrcodetool->LocatePointss[i][3].x;
			result.IDResult[i].point_bl_y = qrcodetool->LocatePointss[i][3].y;
			result.IDResult[i].IfFlip = qrcodetool->IfFlips[i];
		}
		return result.numResults;
	}
	else {
		result.numResults = 0;
		return 0;
	}
}






extern "C" DLL_API  void genQrCode_IDTool(IDTool_QrCode *qrcodetool, char* text_char, int scale, int&size,cv::Mat* qrimage) {
	string text(text_char);
	//
	*qrimage = qrcodetool->genQRCode(text, scale,size);
	//
	return;
}


extern "C" DLL_API  void paintQrCode_IDTool(IDTool_QrCode *qrcodetool, char* text_char, int scale, ccInsPoint center, double angle, cv::Mat* qrimage) {
	string text(text_char);
	//
	auto& qrimagemat = *qrimage;
	qrcodetool->paintQRCode(qrimagemat,  text,  scale, cv::Point2d(center.X, center.Y),  angle);
	//
	return;
}





extern "C" DLL_API  bool SetIDTool_QrCodeParameters(IDTool_QrCode *qrcodetool, ParamNamesID paramname) {

	qrcodetool->SetParameters(paramname);
	return true;
}



extern "C" DLL_API  void genCalibrationTarget_IDTool(IDTool_QrCode *qrcodetool, int CalibtargetWidth, int CalibtargetHeight, float pitchsize, int maxsquaresize,
	int qr_interval_col, int qr_interval_row, int qr_squaresize, int flag_startsquare, int& squaresize, float& dpi, cv::Mat* calibimage) {

	auto& calibimagemat = *calibimage;
	qrcodetool->genCalibrationTarget( CalibtargetWidth,  CalibtargetHeight,  pitchsize,  maxsquaresize,
		 qr_interval_col,  qr_interval_row,  qr_squaresize,  flag_startsquare,  squaresize, dpi, calibimagemat);
	//
	return;
}







//DataMatrix
extern "C" DLL_API  RUNTYPE CreateDataMatrixInstance(IDTool_DataMatrix *& datamatrixtool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	datamatrixtool = new IDTool_DataMatrix();
	//
	return res;
}


extern "C" DLL_API  void DestroyDataMatrixInstance(IDTool_DataMatrix *datamatrixtool) {
	if (datamatrixtool != NULL)
		delete datamatrixtool;
}


extern "C" DLL_API  bool SetImageDataMatrix(IDTool_DataMatrix *datamatrixtool, unsigned char * data, int width, int height, int stride, int channels) {
	if (channels == 1) {
		datamatrixtool->ImageInput = cv::Mat(height, width, CV_8UC1, data,stride);
		return true;
	}
	else if (channels == 3) {
		datamatrixtool->ImageInput = cv::Mat(height, width, CV_8UC3, data,stride);
		return true;
	}
	return false;
}



extern "C" DLL_API  bool SetIDTool_DataMatrixParameters(IDTool_DataMatrix *datamatrixtool, ParamNamesID paramname) {
	datamatrixtool->SetParameters(paramname);
	return true;
}



extern "C" DLL_API  int RunIDTool_DataMatrix(IDTool_DataMatrix * datamatrixtool, IDResults & result) {
	if (datamatrixtool->Run()) {
		result.numResults = datamatrixtool->Text.size();
		result.IDResult = new IDResult[datamatrixtool->Text.size()];
		//
		for (int i = 0; i < result.numResults; i++) {
			//【公共结果】
			result.IDResult[i].PPM = datamatrixtool->PPMs[i];
			result.IDResult[i].id = i;
			result.IDResult[i].Locate.CenterX = datamatrixtool->Locates[i].center.x;
			result.IDResult[i].Locate.CenterY = datamatrixtool->Locates[i].center.y;
			result.IDResult[i].Locate.SideXLength = datamatrixtool->Locates[i].size.width;
			result.IDResult[i].Locate.SideYLength = datamatrixtool->Locates[i].size.height;
			result.IDResult[i].Locate.Rotation = DEG2RAD(-datamatrixtool->Locates[i].angle);   //	
			//
			std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
			std::wstring wstr = converter.from_bytes(datamatrixtool->Text[i]);
			size_t len = wstr.size() + 1;
			result.IDResult[i].Text = new wchar_t[len];
			std::wcscpy(result.IDResult[i].Text, wstr.c_str());
			//【halcon特有结果】
			if (datamatrixtool->IfOpenHalcon!=0) {
				result.IDResult[i].Mirrored = datamatrixtool->Mirroreds[i];
				result.IDResult[i].Polarity = datamatrixtool->Polaritys[i];
				//
				result.IDResult[i].quality_isoiec15415_num = 0;
				result.IDResult[i].quality_isoiec15415_values_num = 0;
				result.IDResult[i].quality_semi_t10_values_num = 0;
				result.IDResult[i].quality_aimdpm_1_2006_num = 0;
				result.IDResult[i].quality_aimdpm_1_2006_values_num = 0;

				if (datamatrixtool->qualityinfo_id == 1) {
					result.IDResult[i].quality_isoiec15415_num = 12;
					result.IDResult[i].quality_isoiec15415 = new float[12];
					result.IDResult[i].quality_isoiec15415_values = new float[12];
					//
					for (int k = 0; k < 12; k++) {
						result.IDResult[i].quality_isoiec15415[k] = datamatrixtool->quality_isoiec15415[i][k];
						result.IDResult[i].quality_isoiec15415_values[k] = datamatrixtool->quality_isoiec15415_values[i][k];
					}
				}
				else if (datamatrixtool->qualityinfo_id == 2) {
					result.IDResult[i].quality_semi_t10_values_num = 21;
					result.IDResult[i].quality_semi_t10_values = new float[21];
					//
					for (int k = 0; k < 21; k++) {
						result.IDResult[i].quality_semi_t10_values[k] = datamatrixtool->quality_semi_t10_values[i][k];
					}
				}
				else if (datamatrixtool->qualityinfo_id == 3) {
					result.IDResult[i].quality_aimdpm_1_2006_num = 13;
					result.IDResult[i].quality_aimdpm_1_2006_values_num = 13;
					result.IDResult[i].quality_aimdpm_1_2006 = new float[13];
					result.IDResult[i].quality_aimdpm_1_2006_values = new float[13];
					//
					for (int k = 0; k < 13; k++) {
						result.IDResult[i].quality_aimdpm_1_2006[k] = datamatrixtool->quality_aimdpm_1_2006[i][k];
						result.IDResult[i].quality_aimdpm_1_2006_values[k] = datamatrixtool->quality_aimdpm_1_2006_values[i][k];
					}
				}
			}
			else {
				result.IDResult[i].Mirrored = -1;
				result.IDResult[i].Polarity = -1;
				//
				result.IDResult[i].quality_isoiec15415_num = 0;
				result.IDResult[i].quality_isoiec15415_values_num = 0;
				result.IDResult[i].quality_semi_t10_values_num = 0;
				result.IDResult[i].quality_aimdpm_1_2006_num = 0;
				result.IDResult[i].quality_aimdpm_1_2006_values_num = 0;
			}
			
		}
		return result.numResults;
	}
	else {
		result.numResults = 0;
		return 0;
	}
}


extern "C" DLL_API  void DestroyIDResults(IDResults result) {
	if (result.IDResult != nullptr) {
		for (int i = 0; i < result.numResults; i++) {
			if (result.IDResult[i].Text != nullptr) {
				delete result.IDResult[i].Text;
				result.IDResult[i].Text = nullptr;
			}
			if (result.IDResult[i].quality_isoiec15415_num > 0 && result.IDResult[i].quality_isoiec15415 != nullptr) {
				delete result.IDResult[i].quality_isoiec15415;
				result.IDResult[i].quality_isoiec15415 = nullptr;
			}
			if (result.IDResult[i].quality_isoiec15415_values_num > 0 && result.IDResult[i].quality_isoiec15415_values != nullptr) {
				delete result.IDResult[i].quality_isoiec15415_values;
				result.IDResult[i].quality_isoiec15415_values = nullptr;
			}
			if (result.IDResult[i].quality_semi_t10_values_num > 0 && result.IDResult[i].quality_semi_t10_values != nullptr) {
				delete result.IDResult[i].quality_semi_t10_values;
				result.IDResult[i].quality_semi_t10_values = nullptr;
			}
			if (result.IDResult[i].quality_aimdpm_1_2006_num > 0 && result.IDResult[i].quality_aimdpm_1_2006 != nullptr) {
				delete result.IDResult[i].quality_aimdpm_1_2006;
				result.IDResult[i].quality_aimdpm_1_2006 = nullptr;
			}
			if (result.IDResult[i].quality_aimdpm_1_2006_values_num > 0 && result.IDResult[i].quality_aimdpm_1_2006_values != nullptr) {
				delete result.IDResult[i].quality_aimdpm_1_2006_values;
				result.IDResult[i].quality_aimdpm_1_2006_values = nullptr;
			}
		}
		if (result.IDResult != nullptr) {
			delete result.IDResult;
			result.IDResult = nullptr;
		}
	}
}


extern "C"  DLL_API int IfHevAvailable(IDTool_DataMatrix * datamatrixtool) {
	return datamatrixtool->IfOpenHalcon;
}