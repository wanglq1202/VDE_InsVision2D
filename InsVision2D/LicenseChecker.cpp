#include "pch.h"
#include "LicenseChecker.h"
#include <mscoree.h>
#include <metahost.h>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <windows.h>
#include <wincrypt.h>
#include <wintrust.h>
#include <psapi.h>
#include <atlbase.h>
#include <atlcom.h>
#include <cor.h>
#include <corerror.h>
#include <strongname.h>
#include <unordered_set>
#include <iomanip>
#include <sstream> 
#include <codecvt>
#include <shlobj.h>

//#define INSWORKS_EDU_VERSION
//#define LOG_Enable

#pragma comment(lib, "mscoree.lib")

#ifndef WINTRUST_ACTION_GENERIC_VERIFY_V2
#define WINTRUST_ACTION_GENERIC_VERIFY_V2 \
    { 0xaac56b, 0xcd44, 0x11d0, { 0x8c, 0xc2, 0x00, 0xc0, 0x4f, 0xc2, 0x95, 0xee } }
#endif

// init
bool LicenseChecker::useEduDll = false;
bool LicenseChecker::verifyDLLSignatureSuccess = false;
bool LicenseChecker::verifySrcDllsSignatureSuccess = false;
bool LicenseChecker::have2DLicense = false;
bool LicenseChecker::have3DLicense = false;
bool LicenseChecker::haveAIRunLicense = false;
bool LicenseChecker::haveAITrainLicense = false;
int LicenseChecker::callCount = 0;

// private functions
void LicenseChecker::LogMessage(const std::wstring& message) const {
#ifdef LOG_Enable
	std::wstring recentFolderPath = GetRecentFolderPath();
	std::wofstream logFile(recentFolderPath, std::ios::app); // 打开文件以追加模式写入
	if (!logFile.is_open()) {
		std::cerr << "Unable to open file to write log" << std::endl;
		return;
	}
	logFile << message << std::endl;
#endif
}
//
std::wstring LicenseChecker::GetRecentFolderPath() const 
{
	wchar_t path[MAX_PATH];
	if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_RECENT, NULL, 0, path))) {
		return std::wstring(path) + L"\\InsLicenseCheckerResults.txt";
	}
	else {
		return L"\\D:InsLicenseCheckerResults.txt";
	}
}

//Ctor
LicenseChecker::LicenseChecker()
{
	LicensesManager licenses_manager;

#ifdef INSWORKS_EDU_VERSION
	// 防止EDU的dll被用到Commercial
#define IsEDU
	// EDU时间记录
	startTime = std::chrono::steady_clock::now();
	// 防止EDU的dll被二次开发
	verifySrcDllsSignatureSuccess = LicenseChecker::CheckSourceDllsWhitelist();
	verifySrcDllsSignatureSuccess = LicenseChecker::CheckSourceDllsBlacklist();
	// EDU次数限制
	callCount = 0;
	// EDU时间限制
	// 设置目标时间
	target_tm = {};
	target_tm.tm_year = 2026 - 1900; // 年份从 1900 开始
	target_tm.tm_mon = 3 - 1;        // 月份从 0 开始
	target_tm.tm_mday = 24;
	target_tm.tm_hour = 15;
	target_tm.tm_min = 0;
	target_tm.tm_sec = 0;
	// Release time
	release_tm = {};
	release_tm.tm_year = 2025 - 1900; // 年份从 1900 开始
	release_tm.tm_mon = 3 - 1;        // 月份从 0 开始
	release_tm.tm_mday = 24;
	release_tm.tm_hour = 15;
	release_tm.tm_min = 0;
	release_tm.tm_sec = 0;
#else
	//加密供应商Check Commercial
	// id = 1: 2D module
	// id = 2: 3D module
	// id = 3: AI Run module
	// id = 4: AI Train module
	have2DLicense = licenses_manager.check_module_exist(1);
	have3DLicense = licenses_manager.check_module_exist(2);
	haveAIRunLicense = licenses_manager.check_module_exist(3);
	haveAITrainLicense = licenses_manager.check_module_exist(4);
	// 防止EDU的dll被用到Commercial
	useEduDll = LicenseChecker::CheckCppVersionIsEDU();
#endif

	// 验证CppDLL签名
	verifyDLLSignatureSuccess = LicenseChecker::VerifyCppDLLSignature();
}

LicenseChecker& LicenseChecker::getInstance()
{
	static LicenseChecker instance;
	return instance;
}

RUNTYPE LicenseChecker::Have2DLicense()
{
	return RUNTYPE::Success;
#ifdef INSWORKS_EDU_VERSION
	return getInstance().CheckEducation();
#else
	if(getInstance().have2DLicense == false)
		return RUNTYPE::Error;
	return getInstance().CheckCommerical();
#endif
}

RUNTYPE LicenseChecker::Have3DLicense()
{
	return RUNTYPE::Success;;
#ifdef INSWORKS_EDU_VERSION
	return getInstance().CheckEducation();
#else
	if (getInstance().have3DLicense == false)
		return RUNTYPE::Error;
	return getInstance().CheckCommerical();
#endif
}

RUNTYPE LicenseChecker::HaveAIRunLicense()
{
#ifdef INSWORKS_EDU_VERSION
	return getInstance().CheckEducation();
#else
	if (getInstance().haveAIRunLicense == false)
		return RUNTYPE::Error;
	return getInstance().CheckCommerical();
#endif
}

RUNTYPE LicenseChecker::HaveAITrainLicense()
{
#ifdef INSWORKS_EDU_VERSION
	return getInstance().CheckEducation();
#else
	if (getInstance().haveAITrainLicense == false)
		return RUNTYPE::Error;
	return getInstance().CheckCommerical();
#endif
}

RUNTYPE LicenseChecker::CheckEducation()
{
	if (!getInstance().CheckDateIsOk())
	{
		return RUNTYPE::EduLicenseExpire;
	}

	if (!verifySrcDllsSignatureSuccess || !verifyDLLSignatureSuccess || !getInstance().CheckEnvironment()) return RUNTYPE::Error;

	//if (!getInstance().CheckIncrement() || !getInstance().CheckTimeOut()) return RUNTYPE::EduTimeOut;

	return RUNTYPE::Success;
}

RUNTYPE LicenseChecker::CheckCommerical()
{
	if (useEduDll) return RUNTYPE::Error;

	if (verifyDLLSignatureSuccess) return RUNTYPE::Success;

	return RUNTYPE::Error;
}

bool LicenseChecker::CheckTimeOut() const
{
	try
	{
		//return true;
		std::chrono::time_point<std::chrono::steady_clock> now = std::chrono::steady_clock::now();
		std::chrono::seconds duration = std::chrono::duration_cast<std::chrono::seconds>(now - startTime);
		std::cout << "Duration: " << duration.count() << " seconds" << std::endl;

		bool res = duration.count() <= 43200; // 秒
		return res;
	}
	catch (const std::exception& e)
	{
		LogMessage(L"LicenseChecker::CheckTimeOut() error: " + std::wstring(e.what(), e.what() + strlen(e.what())));

		return false;
	}
}

bool LicenseChecker::CheckDateIsOk()
{
	// 获取当前时间
	auto now = std::chrono::system_clock::now();
	std::time_t now_c = std::chrono::system_clock::to_time_t(now);
	std::tm now_tm = *std::localtime(&now_c);

	// 将目标时间转换为 time_t
	std::time_t target_time = std::mktime(&target_tm);
	std::time_t release_time = std::mktime(&release_tm);

	// 比较当前时间和目标时间
	if (now_c <= target_time && now_c >= release_time)
	{
		return true;
	}
	else
	{
		LogMessage(L"CheckDate error: now is " + std::to_wstring(now_c) + L"; target is " + std::to_wstring(target_time));

		return false;
	}

	return false;
}

int LicenseChecker::GetExpirationTime() const 
{
	int year = (target_tm.tm_year + 1900) % 100; // 取年份的后两位
	int month = target_tm.tm_mon + 1;   // 月份从 0 开始
	int day = target_tm.tm_mday;

	return year * 10000 + month * 100 + day;
}

extern "C" __declspec(dllexport) int GetExpirationTime() 
{
	return LicenseChecker::getInstance().GetExpirationTime();
}

bool LicenseChecker::CheckEnvironment() const
{
	char processName[MAX_PATH] = { 0 };
	if (GetModuleFileNameA(NULL, processName, MAX_PATH))
	{
		std::string name = processName;
		size_t pos = name.find_last_of("\\/");
		if (pos != std::string::npos)
		{
			name = name.substr(pos + 1);
		}

		if (/*name == "Eco_QuickBuild.exe" || */name == "InsWorks.VDE.exe")
		{
			// TODO哈希值每次都要替换，需要考虑如何自动生成
			return true;
			std::wstring predefinedHash = L"78068c71cf422b1378d268dc8edfc9240a8b822a58d422ac29bf645f12f83a67";

			// 获取环境变量 INSWORKS_VDEROOT 的值
			wchar_t vdeRoot[MAX_PATH];
			if (GetEnvironmentVariableW(L"INSWORKS_VDEROOT", vdeRoot, MAX_PATH) == 0)
			{
				LogMessage(L"Failed to get environment variable INSWORKS_VDEROOT");

				std::wcerr << L"Failed to get environment variable INSWORKS_VDEROOT" << std::endl;
				return false;
			}

			const std::wstring exe = std::wstring(vdeRoot) + L"\\InsWorks.VDE.exe";

			// 计算 InsWorks.VDE.exe 的哈希值
			std::wstring fileHash = CalculateFileHash(exe);


			// 判断哈希值是否匹配
			if (fileHash == predefinedHash)
			{
				std::wcout << L"File hash matches predefined hash" << std::endl;
				return true;
			}
			else
			{
				LogMessage(L"VDE.exe hash does not match predefined hash");

				std::wcerr << L"File hash does not match predefined hash" << std::endl;
				return false;
			}

			return true;
		}
	}

	LogMessage(L"LicenseChecker::CheckEnvironment() error");

	return false;
}

bool LicenseChecker::CheckCppVersionIsEDU() const
{
#ifdef IsEDU
	return true;
#else
	return false;
#endif
}


bool LicenseChecker::VerifyCppDLLSignature() const
{
	LONG lStatus;
	DWORD dwLastError;

	// Initialize the WINTRUST_FILE_INFO structure.
	WINTRUST_FILE_INFO FileData;
	memset(&FileData, 0, sizeof(FileData));
	FileData.cbStruct = sizeof(WINTRUST_FILE_INFO);

	// 获取环境变量 INSWORKS_VDEROOT 的值
	wchar_t vdeRoot[MAX_PATH];
	if (GetEnvironmentVariableW(L"INSWORKS_VDEROOT", vdeRoot, MAX_PATH) == 0)
	{
		LogMessage(L"Failed to get environment variable INSWORKS_VDEROOT");

		std::wcerr << L"Failed to get environment variable INSWORKS_VDEROOT" << std::endl;
		return false;
	}
	std::vector<std::wstring> dllPaths = {
		std::wstring(vdeRoot) + L"\\x64\\Ins3DAppend.dll",
		std::wstring(vdeRoot) + L"\\x64\\Ins3dProcessing.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsBlobConnection.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsColor.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsFind.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsFit.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsID.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsProcessing.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsSearchMax.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsSupportApis.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsSurfaceFX.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsUtility.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsVision2DBase.dll",
		std::wstring(vdeRoot) + L"\\x64\\InsVision2DCore.dll",
		std::wstring(vdeRoot) + L"\\x64\\TemplateMatching.dll",
		std::wstring(vdeRoot) + L"\\x64\\Ins2DKernelV1.dll",
		std::wstring(vdeRoot) + L"\\x64\\Ins3DKernelV2.dll",
	};

	std::vector<LPCWSTR> dllList;
	for (const auto& path : dllPaths) {
		dllList.push_back(path.c_str());
	}

	for (const auto& dllPath : dllList)
	{
		if (GetFileAttributesW(dllPath) != INVALID_FILE_ATTRIBUTES)
		{
			FileData.pcwszFilePath = dllPath;
		}
		else
		{
			std::wcerr << L"File not found: " << dllPath << std::endl;
			return false;
		}

		FileData.hFile = NULL;
		FileData.pgKnownSubject = NULL;

		// Initialize the WINTRUST_DATA structure.
		WINTRUST_DATA WinTrustData;
		memset(&WinTrustData, 0, sizeof(WinTrustData));
		WinTrustData.cbStruct = sizeof(WINTRUST_DATA);
		WinTrustData.pPolicyCallbackData = NULL;
		WinTrustData.pSIPClientData = NULL;
		WinTrustData.dwUIChoice = WTD_UI_NONE;
		WinTrustData.fdwRevocationChecks = WTD_REVOKE_NONE;
		WinTrustData.dwUnionChoice = WTD_CHOICE_FILE;
		WinTrustData.pFile = &FileData;
		WinTrustData.dwStateAction = WTD_STATEACTION_VERIFY;
		WinTrustData.hWVTStateData = NULL;
		WinTrustData.pwszURLReference = NULL;
		WinTrustData.dwProvFlags = WTD_SAFER_FLAG | WTD_REVOCATION_CHECK_NONE;
		WinTrustData.dwUIContext = 0;

		GUID WVTPolicyGUID = WINTRUST_ACTION_GENERIC_VERIFY_V2;

		// WinVerifyTrust verifies that the file is trusted for the specified action.
		lStatus = WinVerifyTrust(NULL, &WVTPolicyGUID, &WinTrustData);

		if (lStatus != ERROR_SUCCESS && lStatus != CERT_E_CHAINING && lStatus != CERT_E_UNTRUSTEDROOT)
		{
			LogMessage(L"LicenseChecker::VerifyCppDLLSignature() failed for: " + std::wstring(dllPath));
			return false;
		}
	}

	return true;
}

bool LicenseChecker::VerifySourceDllSignature(const std::wstring& filePath)
{
	// 检查文件是否存在
	if (GetFileAttributesW(filePath.c_str()) == INVALID_FILE_ATTRIBUTES)
	{
		LogMessage(L"LicenseChecker::VerifySourceDllSignature() error: file not found: " + filePath);
		return false;
	}

	// 获取 ICLRMetaHost 接口
	CComPtr<ICLRMetaHost> metaHost;
	HRESULT hr = CLRCreateInstance(CLSID_CLRMetaHost, IID_ICLRMetaHost, (void**)&metaHost);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to get ICLRMetaHost interface: " << std::hex << hr << std::endl;
		return false;
	}

	// 获取 ICLRRuntimeInfo 接口
	CComPtr<ICLRRuntimeInfo> runtimeInfo;
	hr = metaHost->GetRuntime(L"v4.0.30319", IID_ICLRRuntimeInfo, (void**)&runtimeInfo);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to get ICLRRuntimeInfo interface: " << std::hex << hr << std::endl;
		return false;
	}

	// 获取 ICLRStrongName 接口
	CComPtr<ICLRStrongName> clrStrongName;
	hr = runtimeInfo->GetInterface(CLSID_CLRStrongName, IID_ICLRStrongName, (void**)&clrStrongName);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to get ICLRStrongName interface: " << std::hex << hr << std::endl;
		return false;
	}

	// 验证强签名
	BOOLEAN wasVerified = FALSE;
	hr = clrStrongName->StrongNameSignatureVerificationEx(filePath.c_str(), TRUE, &wasVerified);
	if (FAILED(hr) || !wasVerified)
	{
		std::wcerr << L"StrongNameSignatureVerificationEx failed: " << std::hex << hr << std::endl;
		return false;
	}

	// 获取程序集名称
	CComPtr<IMetaDataDispenser> metaDataDispenser;
	hr = CoCreateInstance(CLSID_CorMetaDataDispenser, NULL, CLSCTX_INPROC_SERVER, IID_IMetaDataDispenser, (void**)&metaDataDispenser);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to create MetaDataDispenser: " << std::hex << hr << std::endl;
		return false;
	}

	CComPtr<IMetaDataAssemblyImport> metaDataAssemblyImport;
	hr = metaDataDispenser->OpenScope(filePath.c_str(), ofRead, IID_IMetaDataAssemblyImport, (IUnknown**)&metaDataAssemblyImport);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to open scope: " << std::hex << hr << std::endl;
		return false;
	}

	mdAssembly assembly;
	hr = metaDataAssemblyImport->GetAssemblyFromScope(&assembly);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to get assembly from scope: " << std::hex << hr << std::endl;
		return false;
	}

	const BYTE* publicKey;
	ULONG publicKeySize;
	hr = metaDataAssemblyImport->GetAssemblyProps(assembly, (const void**)&publicKey, &publicKeySize, NULL, NULL, NULL, NULL, NULL, NULL);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to get assembly properties: " << std::hex << hr << std::endl;
		return false;
	}

	// 获取公钥令牌
	BYTE* publicKeyToken = nullptr;
	DWORD publicKeyTokenSize = 0;
	hr = clrStrongName->StrongNameTokenFromPublicKey((BYTE*)publicKey, publicKeySize, &publicKeyToken, &publicKeyTokenSize);
	if (FAILED(hr))
	{
		std::wcerr << L"Failed to get public key token: " << std::hex << hr << std::endl;
		return false;
	}

	// 将公钥令牌转换为字符串
	std::wstring publicKeyTokenStr;
	for (DWORD i = 0; i < publicKeyTokenSize; ++i)
	{
		wchar_t buffer[3];
		swprintf_s(buffer, L"%02x", publicKeyToken[i]);
		publicKeyTokenStr += buffer;
	}

	// 释放公钥令牌
	clrStrongName->StrongNameFreeBuffer(publicKeyToken);

	// 签名白名单
	std::vector<std::wstring> whitelistPublicKeys = {
		L"b77a5c561934e089", // mscorlib.dll, ...
		L"b03f5f7f11d50a3a", // System.Drawing.dll, ...
		L"265cc5648ed6d9bf", // Insnex.Vision2D.Core.dll, ...
	};

	// 检查签名是否在白名单
	if (std::find(whitelistPublicKeys.begin(), whitelistPublicKeys.end(), publicKeyTokenStr) == whitelistPublicKeys.end())
	{
		std::wcerr << L"Public key token not in whitelist: " << publicKeyTokenStr << std::endl;
		return false;
	}

	return true;
}

bool LicenseChecker::CheckSourceDllsWhitelist()
{
	//TODO 杀伤面过大，无法调试
	return true;

	// 获取当前进程的句柄
	HANDLE hProcess = GetCurrentProcess();
	if (hProcess == NULL)
	{
		std::wcerr << L"Failed to get current process handle" << std::endl;
		return false;
	}

	// 获取加载的模块数量
	HMODULE hMods[1024];
	DWORD cbNeeded;
	if (!EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded))
	{
		std::wcerr << L"Failed to enumerate process modules" << std::endl;
		return false;
	}

	// 获取系统目录路径
	wchar_t systemDir[MAX_PATH];
	if (!GetSystemDirectory(systemDir, MAX_PATH))
	{
		std::wcerr << L"Failed to get system directory" << std::endl;
		return false;
	}

	// 忽略的 DLL 名称
	std::unordered_set<std::wstring> ignoreDllNames = {
		L"InsWorks.VDE.exe",//VDE

		L"cimgui.dll",//x64
		L"countfeaturesmethole_dll.dll",
		L"gdal200.dll",
		L"Ins2DKernelV1.dll",
		L"Ins3DAppend.dll",
		L"Ins3DKernelV2.dll",
		L"Ins3dProcessing.dll",
		L"InsBlobConnection.dll",
		L"InsBlobConnectionVpro.dll",
		L"InsColor.dll",
		L"InsFind.dll",
		L"InsFit.dll",
		L"InsID.dll",
		L"InsProcessing.dll",
		L"InsSearchMax.dll",
		L"InsSupportApis.dll",
		L"InsSurfaceFX.dll",
		L"InsUtility.dll",
		L"insView.dll",
		L"InsVision2DBase.dll",
		L"InsVision2DCore.dll",
		L"ins_image_enhance.dll",
		L"libdmtx.dll",
		L"libgmp-10.dll",
		L"msvcp140.dll",
		L"opencv_core460.dll",
		L"opencv_dnn460.dll",
		L"opencv_imgproc460.dll",
		L"opencv_wechat_qrcode460.dll",
		L"opencv_world460.dll",
		L"pcl_common.dll",
		L"pcl_features.dll",
		L"pcl_filters.dll",
		L"pcl_kdtree.dll",
		L"pcl_ml.dll",
		L"pcl_octree.dll",
		L"pcl_sample_consensus.dll",
		L"pcl_search.dll",
		L"pcl_segmentation.dll",
		L"pcl_surface.dll",
		L"Qt5Core.dll",
		L"Qt5Gui.dll",
		L"Qt5OpenGL.dll",
		L"Qt5PrintSupport.dll",
		L"Qt5Svg.dll",
		L"Qt5Widgets.dll",
		L"slm_runtime.dll",
		L"slm_runtime_dev.dll",
		L"TemplateMatching.dll",
		L"ucrtbased.dll",
		L"vcomp140.dll",
		L"vcruntime140.dll",
		L"vcruntime140d.dll",
		L"vcruntime140_1.dll",
		L"visionci_hdr.dll",
		L"VC_redist.x64.exe",

		L"libSkiaSharp.dll",//Reference Assemblies
		L"Microsoft.Xaml.Behaviors.dll",
		L"OpenCvSharp.dll",
		L"OpenCvSharp.Extensions.dll",
		L"OpenCvSharpExtern.dll",
		L"SkiaSharp.dll",
		L"System.Buffers.dll",
		L"System.Memory.dll",
		L"System.Numerics.Vectors.dll",
		L"System.Reactive.dll",
		L"System.Runtime.CompilerServices.Unsafe.dll",
		L"System.Threading.Tasks.Extensions.dll",
		L"YamlDotNet.dll",

		L"slm_runtime_dev.dll",//slm
		L"slm_runtime.dll",
		L"slm_runtime_windows_08197F_x64.dll",
		L"slm_runtime_windows_08197F_x86.dll",

		L"Alternet.Common.Python.v9.dll",//ThirdParty
		L"Alternet.Common.v9.dll",
		L"Alternet.Editor.Common.v9.dll",
		L"Alternet.Editor.Python.v9.dll",
		L"Alternet.Editor.v9.dll",
		L"Alternet.Scripter.Common.v9.dll",
		L"Alternet.Scripter.Debugger.Common.v9.dll",
		L"Alternet.Scripter.Debugger.UI.v9.dll",
		L"Alternet.Scripter.Integration.v9.dll",
		L"Alternet.Scripter.Python.Debugger.v9.dll",
		L"Alternet.Scripter.Python.Embedded.v9.dll",
		L"Alternet.Scripter.Python.v9.dll",
		L"Alternet.Syntax.Parsers.Advanced.Python.v9.dll",
		L"Alternet.Syntax.v9.dll",
		L"ControlzExV4.dll",
		L"Fleck.dll",
		L"libSkiaSharp.dll",
		L"MetadataExtractor.dll",
		L"Microsoft.WindowsAPICodePack.dll",
		L"Microsoft.WindowsAPICodePack.Shell.dll",
		L"Microsoft.Xaml.Behaviors.dll",
		L"Mono.Cecil.dll",
		L"Mono.Cecil.Mdb.dll",
		L"Mono.Cecil.Pdb.dll",
		L"Mono.Cecil.Rocks.dll",
		L"OpenCvSharp.dll",
		L"OpenCvSharp.Extensions.dll",
		L"OpenCvSharpExtern.dll",
		L"Python.Runtime.dll",
		L"QWhale.Common.dll",
		L"QWhale.Editor.dll",
		L"QWhale.Syntax.dll",
		L"QWhale.Syntax.Parsers.dll",
		L"ScottPlot.dll",
		L"ScottPlot.WinForms.dll",
		L"SkiaSharp.dll",
		L"Someta.dll",
		L"Someta.Fody.dll",
		L"System.Buffers.dll",
		L"System.Drawing.Common.dll",
		L"System.IO.Packaging.dll",
		L"System.Memory.dll",
		L"System.Numerics.Vectors.dll",
		L"System.Reactive.dll",
		L"System.Runtime.CompilerServices.Unsafe.dll",
		L"System.Runtime.InteropServices.RuntimeInformation.dll",
		L"System.Threading.Tasks.Extensions.dll",
		L"System.ValueTuple.dll",


		L"api-ms-win-core-console-l1-1-0.dll",//Plug-ins
		L"api-ms-win-core-console-l1-2-0.dll",
		L"api-ms-win-core-datetime-l1-1-0.dll",
		L"api-ms-win-core-debug-l1-1-0.dll",
		L"api-ms-win-core-errorhandling-l1-1-0.dll",
		L"api-ms-win-core-file-l1-1-0.dll",
		L"api-ms-win-core-file-l1-2-0.dll",
		L"api-ms-win-core-file-l2-1-0.dll",
		L"api-ms-win-core-handle-l1-1-0.dll",
		L"api-ms-win-core-heap-l1-1-0.dll",
		L"api-ms-win-core-interlocked-l1-1-0.dll",
		L"api-ms-win-core-libraryloader-l1-1-0.dll",
		L"api-ms-win-core-localization-l1-2-0.dll",
		L"api-ms-win-core-memory-l1-1-0.dll",
		L"api-ms-win-core-namedpipe-l1-1-0.dll",
		L"api-ms-win-core-processenvironment-l1-1-0.dll",
		L"api-ms-win-core-processthreads-l1-1-0.dll",
		L"api-ms-win-core-processthreads-l1-1-1.dll",
		L"api-ms-win-core-profile-l1-1-0.dll",
		L"api-ms-win-core-rtlsupport-l1-1-0.dll",
		L"api-ms-win-core-string-l1-1-0.dll",
		L"api-ms-win-core-synch-l1-1-0.dll",
		L"api-ms-win-core-synch-l1-2-0.dll",
		L"api-ms-win-core-sysinfo-l1-1-0.dll",
		L"api-ms-win-core-timezone-l1-1-0.dll",
		L"api-ms-win-core-util-l1-1-0.dll",
		L"api-ms-win-crt-conio-l1-1-0.dll",
		L"api-ms-win-crt-convert-l1-1-0.dll",
		L"api-ms-win-crt-environment-l1-1-0.dll",
		L"api-ms-win-crt-filesystem-l1-1-0.dll",
		L"api-ms-win-crt-heap-l1-1-0.dll",
		L"api-ms-win-crt-locale-l1-1-0.dll",
		L"api-ms-win-crt-math-l1-1-0.dll",
		L"api-ms-win-crt-multibyte-l1-1-0.dll",
		L"api-ms-win-crt-private-l1-1-0.dll",
		L"api-ms-win-crt-process-l1-1-0.dll",
		L"api-ms-win-crt-runtime-l1-1-0.dll",
		L"api-ms-win-crt-stdio-l1-1-0.dll",
		L"api-ms-win-crt-string-l1-1-0.dll",
		L"api-ms-win-crt-time-l1-1-0.dll",
		L"api-ms-win-crt-utility-l1-1-0.dll",
		L"cbw64.dll",
		L"concrt140.dll",
		L"cudart64_102.dll",
		L"freetype.dll",
		L"Gdk.dll",
		L"GdkAppMeshBoundingBox.dll",
		L"GdkAppMeshPlane.dll",
		L"GdkAppMeshProjection.dll",
		L"GdkAppMeshTemplateMatching.dll",
		L"GdkAppProfileClosedArea.dll",
		L"GdkAppProfileFilter.dll",
		L"GdkAppProfileMask.dll",
		L"GdkAppProfileTransform.dll",
		L"GdkAppProfileXLine.dll",
		L"GdkAppRawProfileMatching.dll",
		L"GdkAppSurfaceAlignRing.dll",
		L"GdkAppSurfaceAlignWide.dll",
		L"GdkAppSurfaceBlob.dll",
		L"GdkAppSurfaceBoundingBoxAdvanced.dll",
		L"GdkAppSurfaceCylinder.dll",
		L"GdkAppSurfaceFeatureMask.dll",
		L"GdkAppSurfaceMergeWide.dll",
		L"GdkAppSurfaceMesh.dll",
		L"GdkAppSurfaceOcr.dll",
		L"GdkAppSurfacePatternMatching.dll",
		L"GdkAppSurfacePlaneAdvanced.dll",
		L"GdkAppSurfaceSphere.dll",
		L"gdkappve.dll",
		L"GdkElementLib.dll",
		L"GdkHelperLib.dll",
		L"GdkIconvLib.dll",
		L"GdkTopoGeomIO.dll",
		L"GdkTopoGeomLib.dll",
		L"GdkVisionLib.dll",
		L"GdkZbarLib.dll",
		L"GoApi.dll",
		L"GoCommon.dll",
		L"GoPipe.dll",
		L"GoPlugin.dll",
		L"GoSdk.dll",
		L"GoSdkNet.dll",
		L"GoSensor.dll",
		L"GoSensorApp.dll",
		L"GoSensorAppLib.dll",
		L"GoTools.dll",
		L"GoVision.dll",
		L"GoXLogger.dll",
		L"Insnex.Plugins.HIK2DCamera.dll",
		L"Insnex.Plugins.LMI3DCamera.dll",
		L"Insnex.Plugins.SmartRay3DDualHeadCamera.dll",
		L"Insnex.Plugins.SmartRray3DCamera.dll",
		L"Insnex.Plugins.SSZN3DCamera.dll",
		L"kApi.dll",
		L"kApiNet.dll",
		L"kDevice.dll",
		L"kFactoryApi.dll",
		L"kFireSync.dll",
		L"kHardwareVirtual.dll",
		L"kVision.dll",
		L"mfc140u.dll",
		L"mfcm140u.dll",
		L"msvcp140.dll",
		L"MvCameraControl.Net.dll",
		L"MXIO.dll",
		L"OpenCvSharp.dll",
		L"opencv_core320.dll",
		L"opencv_flann320.dll",
		L"opencv_imgproc320.dll",
		L"opencv_photo320.dll",
		L"pvt.cppan.demo.danbloomberg.leptonica-1.78.0.dll",
		L"pvt.cppan.demo.jpeg-9.2.0.dll",
		L"pvt.cppan.demo.madler.zlib-1.2.11.dll",
		L"pvt.cppan.demo.openjpeg.openjp2-2.3.0.dll",
		L"pvt.cppan.demo.png-1.6.35.dll",
		L"pvt.cppan.demo.tiff-4.0.9.dll",
		L"pvt.cppan.demo.webp-0.6.1.dll",
		L"pvt.cppan.demo.xz_utils.lzma-5.2.4.dll",
		L"SkiaSharp.dll",
		L"SmartRay_api-x64.dll",
		L"SmartRay_api_csharp-x64.dll",
		L"SR7Link.dll",
		L"SRAPI_CSharp-x64.dll",
		L"System.Buffers.dll",
		L"System.Memory.dll",
		L"System.Numerics.Vectors.dll",
		L"System.Runtime.CompilerServices.Unsafe.dll",
		L"tesseract41.dll",
		L"ucrtbase.dll",
		L"vccorlib140.dll",
		L"vcruntime140.dll",
		L"vcruntime140_1.dll",

		L"cublas64_11.dll",
		L"cublasLt64_11.dll",
		L"cudart64_110.dll",
		L"cudnn64_8.dll",
		L"innxruntime.dll",
		L"InsAIRuntimeSDK2_0.dll",
		L"InsAIRuntimeSDK2_0.OldCog.dll",
		L"InsAIRuntimeSDK2_0_cascade.dll",
		L"libprotobuf.dll",
		L"nvinfer.dll",
		L"nvinfer_builder_resource.dll",
		L"nvinfer_plugin.dll",
		L"nvonnxparser.dll",
		L"nvparsers.dll",
		L"zlibwapi.dll",

		//iconengines",
		L"qsvgicon.dll",

		//imageformats",
		L"qgif.dll",
		L"qicns.dll",
		L"qico.dll",
		L"qjpeg.dll",
		L"qsvg.dll",
		L"qtga.dll",
		L"qtiff.dll",
		L"qwbmp.dll",
		L"qwebp.dll",

		//platforms",
		L"qwindows.dll",

		//pyinter",
		L"Alternet.Common.Python.v9.dll",
		L"Alternet.Common.v9.dll",
		L"Alternet.Editor.Common.v9.dll",
		L"Alternet.Editor.Python.v9.dll",
		L"Alternet.Editor.v9.dll",
		L"Alternet.Scripter.Common.v9.dll",
		L"Alternet.Scripter.Debugger.Common.v9.dll",
		L"Alternet.Scripter.Debugger.UI.v9.dll",
		L"Alternet.Scripter.Integration.v9.dll",
		L"Alternet.Scripter.Python.Debugger.v9.dll",
		L"Alternet.Scripter.Python.Embedded.v9.dll",
		L"Alternet.Scripter.Python.v9.dll",
		L"Alternet.Syntax.Parsers.Advanced.Python.v9.dll",
		L"Alternet.Syntax.v9.dll",
		L"Insnex.Pyscript.Support.dll",
		L"Newtonsoft.Json.dll",
		L"Python.Runtime.dll",

		L"Someta.dll",
		L"Someta.Fody.dll",

		L"Resource.dll",//other
		L"WordStrokeHelper64.dll",
	};

	// 遍历所有加载的模块
	for (unsigned int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++)
	{
		wchar_t szModName[MAX_PATH];
		// 获取模块文件名
		DWORD result = GetModuleFileNameEx(hProcess, hMods[i], szModName, sizeof(szModName) / sizeof(wchar_t));
		if (result > 0)
		{
			// 检查模块是否包含 .dll 或 .exe 扩展名
			if (wcsstr(szModName, L".dll") == nullptr && wcsstr(szModName, L".exe") == nullptr)
			{
				std::wcout << L"Skipping non-DLL/EXE file: " << szModName << std::endl;
				continue;
			}

			if (wcsstr(szModName, L"C:\\WINDOWS") == szModName)
			{
				std::wcout << L"Skipping C:\\WINDOWS DLL: " << szModName << std::endl;
				continue;
			}

			// 检查模块是否位于系统目录或其子目录中
			if (PathIsPrefix(systemDir, szModName))
			{
				std::wcout << L"Skipping system DLL: " << szModName << std::endl;
				continue;
			}

			// 检查模块是否为 .NET 或 Windows 官方 DLL
			if (wcsstr(szModName, L".NET") != nullptr || wcsstr(szModName, L"Windows") != nullptr)
			{
				std::wcout << L"Skipping .NET or Windows DLL: " << szModName << std::endl;
				continue;
			}

			// 检查模块是否在忽略的 DLL 名称列表中
			std::wstring modName = szModName;
			size_t pos = modName.find_last_of(L"\\/");
			if (pos != std::wstring::npos)
			{
				modName = modName.substr(pos + 1);
			}
			if (ignoreDllNames.find(modName) != ignoreDllNames.end())
			{
				std::wcout << L"Skipping ignored DLL: " << szModName << std::endl;
				continue;
			}

			std::wcout << L"Verifying DLL: " << szModName << std::endl;
			// 验证模块签名
			if (!VerifySourceDllSignature(szModName))
			{
				std::wcerr << L"Signature verification failed for: " << szModName << std::endl;
				return false;
			}
			else
			{
				//logFile << L"Successful for: " << szModName << std::endl;
			}
		}
		else
		{
			DWORD error = GetLastError();
			//logFile << L"Failed to get module file name for module: " << hMods[i] << L" with error: " << error << std::endl;
			std::wcerr << L"Failed to get module file name for module: " << hMods[i] << L" with error: " << error << std::endl;
		}
	}

	return true;
}


bool LicenseChecker::CheckSourceDllsBlacklist()
{
	//TODO C++可能无权限加载C#的CLR等组件，需要考虑是否需要增加权限
	return true;

	// 获取环境变量 INSWORKS_VDEROOT 的值
	wchar_t vdeRoot[MAX_PATH];
	if (GetEnvironmentVariableW(L"INSWORKS_VDEROOT", vdeRoot, MAX_PATH) == 0)
	{
		std::wcerr << L"Failed to get environment variable INSWORKS_VDEROOT" << std::endl;
		return false;
	}

	// 黑名单中的 DLL 文件
	std::vector<std::wstring> blacklistDlls = {
		std::wstring(vdeRoot) + L"\\InsWorks.VDE.exe", //TODO 
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.ImageFile.Controls.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.ImageFile.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.License.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Nexio.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Pyscript.Support.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.ToolEditor.Components.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.ToolEditor.Controls.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.ToolEditor.Stylet.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.ToolEditor.TreeView.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.UI.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.AI.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.AI.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.CalibFix.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.CalibFix.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Color.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Color.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Common.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.ComputationalImaging.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.ComputationalImaging.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Core.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Dimensioning.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Dimensioning.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Display.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Finder.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Finder.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Identifer.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Identifer.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.ImageProcessing.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.ImageProcessing.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Intersection.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Intersection.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Measurement.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Measurement.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.PatternMatch.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.PatternMatch.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.Share.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.ToolBlock.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision2D.ToolBlock.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Calibration.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Calibration.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Core.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.CorePlus.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Dimensioning.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Dimensioning.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Display.dll",
		std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Inspection.Controls.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.Vision3D.Inspection.dll",
		//std::wstring(vdeRoot) + L"\\ReferencedAssemblies\\Insnex.VisionCore.dll"
	};

	// 遍历黑名单中的 DLL 文件
	for (const auto& dllPath : blacklistDlls)
	{
		std::wcout << L"Verifying blacklisted DLL: " << dllPath << std::endl;
		// 验证模块签名
		if (!VerifySourceDllSignature(dllPath))
		{
			std::wcerr << L"Signature verification failed for blacklisted DLL: " << dllPath << std::endl;
			//return false;
		}
	}

	return true;
}


bool LicenseChecker::CheckIncrement()
{
	callCount++;
	if (callCount > 5000)
	{
		LogMessage(L"LicenseChecker::CheckIncrement() error: callCount = " + std::to_wstring(callCount));

		return false;
	}
	return true;
}

std::wstring LicenseChecker::CalculateFileHash(const std::wstring& filePath) const
{
	HCRYPTPROV hProv = 0;
	HCRYPTHASH hHash = 0;
	HANDLE hFile = INVALID_HANDLE_VALUE;
	BYTE buffer[1024];
	DWORD bytesRead = 0;
	BYTE hash[32];
	DWORD hashSize = sizeof(hash);
	std::wstringstream hashString;

	// 打开文件
	hFile = CreateFileW(filePath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
	{
		std::wcerr << L"Failed to open file: " << filePath << std::endl;
		return L"";
	}

	// 获取加密提供程序句柄
	if (!CryptAcquireContextW(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
	{
		std::wcerr << L"Failed to acquire cryptographic provider context" << std::endl;
		CloseHandle(hFile);
		return L"";
	}

	// 创建哈希对象
	if (!CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash))
	{
		std::wcerr << L"Failed to create hash object" << std::endl;
		CryptReleaseContext(hProv, 0);
		CloseHandle(hFile);
		return L"";
	}

	// 读取文件并计算哈希值
	while (ReadFile(hFile, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead != 0)
	{
		if (!CryptHashData(hHash, buffer, bytesRead, 0))
		{
			std::wcerr << L"Failed to hash data" << std::endl;
			CryptDestroyHash(hHash);
			CryptReleaseContext(hProv, 0);
			CloseHandle(hFile);
			return L"";
		}
	}

	// 获取哈希值
	if (CryptGetHashParam(hHash, HP_HASHVAL, hash, &hashSize, 0))
	{
		for (DWORD i = 0; i < hashSize; i++)
		{
			hashString << std::hex << std::setw(2) << std::setfill(L'0') << hash[i];
		}
	}
	else
	{
		std::wcerr << L"Failed to get hash value" << std::endl;
	}

	// 清理资源
	CryptDestroyHash(hHash);
	CryptReleaseContext(hProv, 0);
	CloseHandle(hFile);

	return hashString.str();
}