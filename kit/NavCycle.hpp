#pragma once
#include <ctime>
#include <cstdio>
#include <fstream>
#include <filesystem>
#include <string>
namespace navcycle {
struct Status {std::string message;bool warning=true;};
inline std::time_t utc(int year,int month,int day){
    std::tm d{};d.tm_year=year-1900;d.tm_mon=month-1;d.tm_mday=day;
    return timegm(&d);
}
// Consecutive 28-day periods, numbered by effective year. Anchor AIRAC 2406.
inline Status inspect(const std::filesystem::path& root,std::time_t now) {
    using namespace std::filesystem;
    path custom=root/"Custom Data";
    if(exists(custom/"earth_424.dat")||exists(custom/"FAACIFP18"))
        return {"ARINC / FAA override  -  verify in native MFD"};
    const char* files[]={"earth_fix.dat","earth_nav.dat","earth_awy.dat"};
    bool addOn=false;
    for(auto file:files)if(exists(custom/file))addOn=true;
    auto dir=addOn?custom:root/"Resources/default data";
    std::string cycle;
    for(auto file:files){
        std::ifstream input(dir/file);
        char header[512]{};
        if(!input.getline(header,sizeof header)||!input.getline(header,sizeof header))
            return {"Missing or unreadable navigation header"};
        std::string s(header);
        auto at=s.find("data cycle ");
        if(at==std::string::npos)return {"Unknown navigation file format"};
        auto value=s.substr(at+11,4);
        if(value.size()!=4||value.find_first_not_of("0123456789")!=std::string::npos)
            return {"Invalid navigation cycle"};
        if(!cycle.empty()&&cycle!=value)return {"Mixed cycles in fix, navigation or airway files"};
        cycle=value;
    }
    int year=2000+std::stoi(cycle.substr(0,2)),number=std::stoi(cycle.substr(2));
    constexpr std::time_t period=28*86400;
    auto jan=utc(year,1,1);
    auto first=jan+((utc(2024,6,13)-jan)%period+period)%period;
    auto start=first+(number-1)*period;
    if(number<1||start>=utc(year+1,1,1))return {"Invalid cycle number"};
    auto end=start+period;
    std::tm date{};gmtime_r(&end,&date);
    char day[24];std::strftime(day,sizeof day,"%Y-%m-%d",&date);
    const char* state=now>=end?"EXPIRED":now<start?"FUTURE":"In date";
    return {std::string(addOn?"Custom ":"Default ")+cycle+"    "+state+"    Rollover "+day+" UTC",now<start||now>=end};
}
}
