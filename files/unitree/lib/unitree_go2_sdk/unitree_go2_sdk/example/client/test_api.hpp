#ifndef __UNITREE_API_HPP_
#define __UNITREE_API_HPP_

#include <unitree/common/json/jsonize.hpp>

using namespace unitree::common;

namespace unitree
{
namespace robot
{

/*service name*/
const std::string SPORT_SERVICE_NAME = "sport";

/*api version*/
const std::string SPORT_API_VERSION = "1.0.0.1";

/*api id*/
const int32_t SPORT_API_ID_DAMP              = 1001;
const int32_t SPORT_API_ID_BALANCESTAND      = 1002;
const int32_t SPORT_API_ID_STOPMOVE          = 1003;
const int32_t SPORT_API_ID_STANDUP           = 1004;
const int32_t SPORT_API_ID_STANDDOWN         = 1005;
const int32_t SPORT_API_ID_RECOVERYSTAND     = 1006;
const int32_t SPORT_API_ID_EULER             = 1007;
const int32_t SPORT_API_ID_MOVE              = 1008;
const int32_t SPORT_API_ID_SIT               = 1009;
const int32_t SPORT_API_ID_RISESIT           = 1010;
const int32_t SPORT_API_ID_SWITCHGAIT        = 1011;
const int32_t SPORT_API_ID_TRIGGER           = 1012;
const int32_t SPORT_API_ID_BODYHEIGHT        = 1013;
const int32_t SPORT_API_ID_FOOTRAISEHEIGHT   = 1014;
const int32_t SPORT_API_ID_SPEEDLEVEL        = 1015;
const int32_t SPORT_API_ID_HELLO             = 1016;
const int32_t SPORT_API_ID_STRETCH           = 1017;
const int32_t SPORT_API_ID_TRAJECTORYFOLLOW  = 1018;
const int32_t SPORT_API_ID_CONTINUOUSGAIT    = 1019;
const int32_t SPORT_API_ID_CONTENT           = 1020;
const int32_t SPORT_API_ID_WALLOW            = 1021;
const int32_t SPORT_API_ID_DANCE1            = 1022;
const int32_t SPORT_API_ID_DANCE2            = 1023;
const int32_t SPORT_API_ID_GETBODYHEIGHT        = 1024;
const int32_t SPORT_API_ID_GETFOOTRAISEHEIGHT   = 1025;
const int32_t SPORT_API_ID_GETSPEEDLEVEL        = 1026;
const int32_t SPORT_API_ID_SWITCHJOYSTICK       = 1027;


class ParameterBool : public Jsonize
{
public:
  ParameterBool() {}
  ~ParameterBool() {}

public:
  void fromJson(JsonMap& json) {
      FromJson(json["flag"], flag);
  }

  void toJson(JsonMap& json) const {
      ToJson(flag, json["flag"]);
  }

public:
  bool flag = false;
};

class ParameterInt : public Jsonize
{
public:
  ParameterInt() {}
  ~ParameterInt() {}

public:
  void fromJson(JsonMap& json) {
      FromJson(json["data"], data);
  }

  void toJson(JsonMap& json) const {
      ToJson(data, json["data"]);
  }

public:
  int data = false;
};

class ParameterFloat : public Jsonize
{
public:
  ParameterFloat() {}
  ~ParameterFloat() {}

public:
  void fromJson(JsonMap& json) {
      FromJson(json["data"], data);
  }

  void toJson(JsonMap& json) const {
      ToJson(data, json["data"]);
  }

public:
  float data = false;
};

class ParameterVec3 : public Jsonize
{
public:
  ParameterVec3() {}
  ~ParameterVec3() {}

public:
  void fromJson(JsonMap& json) {
    FromJson(json["x"], x);
    FromJson(json["y"], y);
    FromJson(json["z"], z);
  }

  void toJson(JsonMap& json) const {
    ToJson(x, json["x"]);
    ToJson(y, json["y"]);
    ToJson(z, json["z"]);
  }

public:
  float x = 0;
  float y = 0;
  float z = 0;
};

class ParameterPathPoint : public Jsonize
{
public:
  ParameterPathPoint() {}
  ~ParameterPathPoint() {}

public:
  void fromJson(JsonMap& json){
    FromJson(json["t_from_start"],    t_from_start);
    FromJson(json["x"],    x);
    FromJson(json["y"],    y);
    FromJson(json["yaw"],  yaw);
    FromJson(json["vx"],   vx);
    FromJson(json["vy"],   vy);
    FromJson(json["vyaw"], vyaw);
  }

  void toJson(JsonMap& json) const{
    ToJson(t_from_start,    json["t_from_start"]);
    ToJson(x,    json["x"]);
    ToJson(y,    json["y"]);
    ToJson(yaw,  json["yaw"]);
    ToJson(vx,   json["vx"]);
    ToJson(vy,   json["vy"]);
    ToJson(vyaw, json["vyaw"]);
  }

public:
  float t_from_start = 0;
  float x = 0;
  float y = 0;
  float yaw = 0;
  float vx = 0;
  float vy = 0;
  float vyaw = 0;
};

}


}


#endif // __UNITREE_API_HPP_