#include <unitree/common/json/jsonize.hpp>

using namespace unitree::common;

namespace unitree
{
namespace robot
{
namespace test
{
/*service name*/
const std::string TEST_SERVICE_NAME = "test";

/*api version*/
const std::string TEST_API_VERSION = "1.0.0.1";

/*api id*/
const int32_t ROBOT_API_ID_TEST_MOVE = 1001;
const int32_t ROBOT_API_ID_TEST_STOP = 1002;

/*
 * Jsonable parameter for Api Move
 * Use unitree::common::ToJsonString function to deserialize.
 */
class MoveParameter : public Jsonize
{
public:
    MoveParameter() :
        vx(0.0), vy(0.0), vyaw(0.0)
    {}

    ~MoveParameter()
    {}

public:
    void fromJson(JsonMap& json)
    {
        FromJson(json["vx"], vx);
        FromJson(json["vy"], vy);
        FromJson(json["vyaw"], vyaw);
    }

    void toJson(JsonMap& json) const
    {
        ToJson(vx, json["vx"]);
        ToJson(vy, json["vy"]);
        ToJson(vyaw, json["vyaw"]);
    }

public:
    float vx;
    float vy;
    float vyaw;
};

}
}
}
