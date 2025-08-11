#pragma once
#include "LicensesManager.h"
#include <chrono>
#include <fstream>

#define LICENSECHECKER_EXPORTS
#ifdef LICENSECHECKER_EXPORTS
#define LICENSECHECKER_API __declspec(dllexport)
#else
#define LICENSECHECKER_API __declspec(dllimport)
#endif

extern "C" __declspec(dllexport) int GetExpirationTime();

class LICENSECHECKER_API LicenseChecker
{
public:
	static bool useEduDll;
	static bool verifyDLLSignatureSuccess;
	static bool verifySrcDllsSignatureSuccess;
	static bool have2DLicense;
	static bool have3DLicense;
	static bool haveAIRunLicense;
	static bool haveAITrainLicense;

	// id = 1: 2D module
	// id = 2: 3D module
	// id = 3: AI Run module
	// id = 4: AI Train module
	static LicenseChecker& getInstance();

	//
	static RUNTYPE Have2DLicense();
	static RUNTYPE Have3DLicense();
	static RUNTYPE HaveAIRunLicense();
	static RUNTYPE HaveAITrainLicense();
	bool CheckCppVersionIsEDU() const;
	bool VerifyCppDLLSignature() const;
	bool VerifySourceDllSignature(const std::wstring& filePath);
	bool CheckSourceDllsWhitelist();
	bool CheckSourceDllsBlacklist();
	RUNTYPE CheckCommerical();
	bool CheckIncrement();
	std::wstring CalculateFileHash(const std::wstring& filePath) const;
	bool CheckDateIsOk();

	//
	RUNTYPE CheckEducation();
	bool CheckTimeOut() const;
	bool CheckEnvironment() const;
	int GetExpirationTime() const;

private:
	LicenseChecker();
	LicenseChecker(const LicenseChecker&) = delete;
	LicenseChecker& operator=(const LicenseChecker&) = delete;

	void LogMessage(const std::wstring& message) const;
	std::wstring GetRecentFolderPath() const;

	std::chrono::time_point<std::chrono::steady_clock> startTime;
	static int callCount;
	std::tm target_tm;
	std::tm release_tm;
};