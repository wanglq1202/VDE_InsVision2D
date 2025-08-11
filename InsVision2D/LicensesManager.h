#pragma once

#include <memory.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <thread>

#define CHECK_LICENSES
#define INSDONGLE_EXPORTS

#ifdef _WIN32
#ifdef INSDONGLE_EXPORTS
#define INSDONGLE_API __declspec(dllexport)
#else
#define INSDONGLE_API __declspec(dllimport)
#endif
#else 
#define INSDONGLE_API
#endif

enum class RUNTYPE
{
    Success = 0,//代表商业版或者教育版成功运行（包括商业版有许可）
    PathError = 1,
    FileError = 2,
    DataError = 3,
    ConfigError = 4,
    Error = 5,
    //EDU 独有错误码，用于返回给C#端，弹窗提示用户
    EduLicenseExpire = 10,
    EduTimeOut = 11,
};

class INSDONGLE_API NoCopyable {
protected:
    NoCopyable() = default;

    ~NoCopyable() = default;

    NoCopyable(const NoCopyable&) = delete;

    NoCopyable& operator=(const NoCopyable&) = delete;
};

class INSDONGLE_API LicensesManager : public NoCopyable {

    static void* licenses_manager_param;
    static char* license_info_json_;
    static const std::string api_password_;
    static const size_t license_id_;
    static size_t api_password_size_;
    static unsigned char* api_password_bytes_;
    static std::once_flag login_flag_;


    static void keep_alive_core();
public:
    LicensesManager();
    ~LicensesManager();

    static bool stop_;
    static std::thread worker_;
    static bool check_module_exist(int id);
    static void keep_alive();

    static bool dongle_present;
    static size_t remaining_icense_time;
};


extern "C" INSDONGLE_API RUNTYPE CreateLicensesHandle(LicensesManager * &mModObj);

extern "C" INSDONGLE_API RUNTYPE CheckModuleExist(LicensesManager * mModObj, int ModuleID, bool& existFlag);

extern "C" INSDONGLE_API RUNTYPE GetLicenseRemainingTime(LicensesManager * mModObj, int& Time);

extern "C" INSDONGLE_API RUNTYPE DisposeLicensesHandle(LicensesManager * &mModObj);
