#include <unitree/go2_idl/LowCmd_.hpp>
#include <unitree/go2_idl/LowState_.hpp>
#include <unitree/go2_idl/SportModeCmd_.hpp>
#include <unitree/go2_idl/SportModeState_.hpp>
#include <unitree/go2_idl/LidarState_.hpp>
#include <unitree/go2_idl/UwbState_.hpp>
#include <unitree/go2_idl/HeightMap_.hpp>
// #include <ros2_idl/Time_.hpp>
//#include <ros2_idl/PointCloud2_.hpp>

#include <unitree/common/dds/dds_easy_model.hpp>
#include <unitree/common/time/time_tool.hpp>
#include <unitree/common/os.hpp>
#include <unitree/common/filesystem/file.hpp>
#include <map>

#include "remote_data.hpp"

#define TOPIC_LOW_CMD "rt/lowcmd"
#define TOPIC_LOW_STATE "rt/lowstate"
#define TOPIC_LF_LOW_STATE "rt/lf/lowstate"
#define TOPIC_SPORT_MODE_CMD "rt/sportmodecmd"
#define TOPIC_SPORT_MODE_STATE "rt/sportmodestate"
#define TOPIC_LF_SPORT_MODE_STATE "rt/lf/sportmodestate"
#define TOPIC_LIDAR_STATE "rt/utlidar/lidar_state"
#define TOPIC_LIDAR_CLOUD "rt/utlidar/cloud"
#define TOPIC_LIDAR_VOXEL_MAP "rt/utlidar/voxel_map"
#define TOPIC_LIDAR_HIGHT_MAP "rt/utlidar/height_map"
#define TOPIC_LIDAR_HIGHT_MAP_ARR "rt/utlidar/height_map_array"
#define TOPIC_UWB_STATE "rt/uwbstate"

using namespace unitree::common;

//sampler class
class HZSampler
{
public:
    enum
    {
        SAMPLE_ITERVAL = 1
    };

    HZSampler() : mSampleInterval(SAMPLE_ITERVAL), mCounter(0)
    {}

    void Init(uint32_t sampleInterval = SAMPLE_ITERVAL)
    {
        if (sampleInterval > 0)
        {
            mSampleInterval = sampleInterval;
        }

        mThreadPtr = CreateRecurrentThread(mSampleInterval * 1000000, &HZSampler::SampleThreadFunction, this);
    }

    void sample()
    {
        LockGuard<Mutex> guard(mMutex);
        ++ mCounter;
    }

private:
    void SampleThreadFunction()
    {
        double c;
        {
            LockGuard<Mutex> guard(mMutex);
            c = mCounter;
            mCounter = 0;
        }

        double hz = c / mSampleInterval;
        std::cout << "Sample HZ: " << hz << std::endl;
    }

private:
    uint32_t mSampleInterval;
    volatile uint32_t mCounter;

    Mutex mMutex;
    ThreadPtr mThreadPtr;
};

HZSampler Sampler;

void SampleHandler(const void* message)
{
    (void)message;
    Sampler.sample();
}

void PrintLowCmd(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::LowCmd_" << std::endl;
    const unitree_go::msg::dds_::LowCmd_* pcmd = (const unitree_go::msg::dds_::LowCmd_*)message;
    const unitree_go::msg::dds_::LowCmd_& cmd = *pcmd;

    std::cout << std::fixed;

    std::cout << "head:" << (int32_t)cmd.head()[0] << " " << (int32_t)cmd.head()[1] << std::endl;
    std::cout << "level_flag:" << (int32_t)cmd.level_flag() << std::endl;
    std::cout << "frame_reserve:" << (int32_t)cmd.frame_reserve() << std::endl;
    std::cout << "sn:" << cmd.sn()[0] << " " << cmd.sn()[1] << std::endl;
    std::cout << "version:" << cmd.version()[0] << " " << cmd.version()[1] << std::endl;
    std::cout << "bandwidth:" << cmd.bandwidth() << std::endl;
    //MOTOR
    {
        const std::array<unitree_go::msg::dds_::MotorCmd_, 20>& motor = cmd.motor_cmd();

        for (size_t i=0; i<12; i++)
        {
            const unitree_go::msg::dds_::MotorCmd_& m = motor[i];

            std::cout << "motor_cmd: #" << i << std::endl;
            std::cout << "    mode:" << (int32_t)m.mode() << std::endl;
            std::cout << "    q:" << m.q() << std::endl;
            std::cout << "    dq:" << m.dq() << std::endl;
            std::cout << "    tau:" << m.tau() << std::endl;
            std::cout << "    kp:" << m.kp() << std::endl;
            std::cout << "    kd:" << m.kd() << std::endl;
            std::cout << "    reserve:" << m.reserve()[0] << " " << m.reserve()[1] << " " << m.reserve()[2] << std::endl;
        }
    }
    //BMS
    {
        const unitree_go::msg::dds_::BmsCmd_& bms = cmd.bms_cmd();

        std::cout << "bms_cmd: #" << std::endl;
        std::cout << "    off:" << (int32_t)bms.off() << std::endl;
        std::cout << "    reserve:" << (int32_t)bms.reserve()[0] << " " << (int32_t)bms.reserve()[1] << " " << (int32_t)bms.reserve()[2] << std::endl;
    }
    {
        REMOTE_DATA_RX rx;
        memcpy(rx.buff, &cmd.wireless_remote()[0], 40);

        std::cout << "wireless_remote: #" << std::endl;
        std::cout << "    head:" << (int32_t)rx.RF_RX.head[0] << " " << (int32_t)rx.RF_RX.head[0] << std::endl;
        std::cout << "    lx:" << rx.RF_RX.lx << std::endl;
        std::cout << "    rx:" << rx.RF_RX.rx << std::endl;
        std::cout << "    ry:" << rx.RF_RX.ry << std::endl;
        std::cout << "    l2:" << rx.RF_RX.L2 << std::endl;
        std::cout << "    ly:" << rx.RF_RX.ly << std::endl;
    }
    std::cout << "led:" << (int32_t)cmd.led()[0] << " " << (int32_t)cmd.led()[1] << " " << (int32_t)cmd.led()[2] << " " << (int32_t)cmd.led()[3] << " " << (int32_t)cmd.led()[4] << " " << (int32_t)cmd.led()[5] << " " << (int32_t)cmd.led()[6] << " " << (int32_t)cmd.led()[7] << " " << (int32_t)cmd.led()[8] << " " << (int32_t)cmd.led()[9] << " " << (int32_t)cmd.led()[10] << " " << (int32_t)cmd.led()[11] << std::endl;

    std::cout << "fan:" << (int32_t)cmd.fan()[0] << " " << (int32_t)cmd.fan()[1] << std::endl;
    std::cout << "gpio:" << cmd.gpio() << std::endl;
    std::cout << "reserve:" << cmd.reserve() << std::endl;
    std::cout << "crc:" << cmd.crc() << std::endl;

    std::cout << std::endl;
}

void PrintLowState(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::LowState_" << std::endl;

    const unitree_go::msg::dds_::LowState_* pstate = (const unitree_go::msg::dds_::LowState_*)message;
    const unitree_go::msg::dds_::LowState_& state = *pstate;

    std::cout << std::fixed;
    std::cout << "head:" << (int32_t)state.head()[0] << " " << (int32_t)state.head()[1] << std::endl;
    std::cout << "level_flag:" << (int32_t)state.level_flag() << std::endl;
    std::cout << "frame_reserve:" << (int32_t)state.frame_reserve() << std::endl;
    std::cout << "sn:" << state.sn()[0] << " " << state.sn()[1] << std::endl;
    std::cout << "version:" << state.version()[0] << " " << state.version()[1] << std::endl;
    std::cout << "bandwidth:" << state.bandwidth() << std::endl;
    //BMS
    {
        const unitree_go::msg::dds_::BmsState_& bms = state.bms_state();

        std::cout << "bms_state: #" << std::endl;
        std::cout << "    version:" << (int32_t)bms.version_high() << " " << (int32_t)bms.version_low() << std::endl;
        std::cout << "    status:" << (int32_t)bms.status() << std::endl;
        std::cout << "    soc:" << (int32_t)bms.soc() << std::endl;
        std::cout << "    current:" << bms.current() << std::endl;
        std::cout << "    cycle:" << bms.cycle() << std::endl;
        std::cout << "    bq_ntc:" << (int32_t)bms.bq_ntc()[0] << " " << (int32_t)bms.bq_ntc()[1] << std::endl;
        std::cout << "    mcu_ntc:" << (int32_t)bms.mcu_ntc()[0] << " " << (int32_t)bms.mcu_ntc()[1] << std::endl;
        std::cout << "    cell_vol:" << bms.cell_vol()[0] << " " << bms.cell_vol()[1] << std::endl;
    }
    //IMU
    {
        const unitree_go::msg::dds_::IMUState_& imu = state.imu_state();

        std::cout << "imu_state: #" << std::endl;
        std::cout << "    quaternion:" << imu.quaternion()[0] << " " << imu.quaternion()[1] << " "
            << imu.quaternion()[2] << " " << imu.quaternion()[3] << std::endl;
        std::cout << "    gyroscope:" << imu.gyroscope()[0] << " " << imu.gyroscope()[1] << " "
            << imu.gyroscope()[2] << std::endl;
        std::cout << "    accelerometer:" << imu.accelerometer()[0] << " " << imu.accelerometer()[1] << " "
            << imu.accelerometer()[2] << std::endl;
        std::cout << "    rpy:" << imu.rpy()[0] << " " << imu.rpy()[1] << " "
            << imu.rpy()[2] << std::endl;
        std::cout << "    temperature:" << (int32_t)imu.temperature() << std::endl;
    }
    //MOTOR
    {
        const std::array<unitree_go::msg::dds_::MotorState_, 20>& motor = state.motor_state();

        for (size_t i=0; i<12; i++)
        {
            const unitree_go::msg::dds_::MotorState_& m = motor[i];

            std::cout << "motor_state: #" << i << std::endl;
            std::cout << "    mode:" << (int32_t)m.mode() << std::endl;
            std::cout << "    q:" << m.q() << std::endl;
            std::cout << "    dq:" << m.dq() << std::endl;
            std::cout << "    ddq:" << m.ddq() << std::endl;
            std::cout << "    tau:" << m.tau_est() << std::endl;
            std::cout << "    q_raw:" << m.q_raw() << std::endl;
            std::cout << "    dq_raw:" << m.dq_raw() << std::endl;
            std::cout << "    ddq_raw:" << m.ddq_raw() << std::endl;
            std::cout << "    temperature:" << (int32_t)m.temperature() << std::endl;
            std::cout << "    lost:" << m.lost() << std::endl;
            std::cout << "    reserve:" << m.reserve()[0] << " " << m.reserve()[1] << std::endl;
        }
    }
    std::cout << "tick:" << state.tick() << std::endl;
    {
        REMOTE_DATA_RX rx;
        memcpy(rx.buff, &state.wireless_remote()[0], 40);

        std::cout << "wireless_remote: #" << std::endl;
        std::cout << "    head:" << (int32_t)rx.RF_RX.head[0] << " " << (int32_t)rx.RF_RX.head[0] << std::endl;
        std::cout << "    lx:" << rx.RF_RX.lx << std::endl;
        std::cout << "    rx:" << rx.RF_RX.rx << std::endl;
        std::cout << "    ry:" << rx.RF_RX.ry << std::endl;
        std::cout << "    l2:" << rx.RF_RX.L2 << std::endl;
        std::cout << "    ly:" << rx.RF_RX.ly << std::endl;
    }
    std::cout << "bit_flag:" << (int32_t)state.bit_flag() << std::endl;
    std::cout << "adc_reel:" << state.adc_reel() << std::endl;
    std::cout << "temperature_ntc1:" << (int32_t)state.temperature_ntc1() << std::endl;
    std::cout << "temperature_ntc2:" << (int32_t)state.temperature_ntc2() << std::endl;
    std::cout << "power_v:" << state.power_v() << std::endl;
    std::cout << "power_a:" << state.power_a() << std::endl;
    std::cout << "fan_frequency:" << state.fan_frequency()[0] << " " << state.fan_frequency()[1] << " " << state.fan_frequency()[2] << " " << state.fan_frequency()[3] << std::endl;
    std::cout << "reserve:" << state.reserve() << std::endl;
    std::cout << "crc:" << state.crc() << std::endl;
    std::cout << std::endl;
}

void PrintSportModeCmd(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::SportModeCmd_" << std::endl;
    const unitree_go::msg::dds_::SportModeCmd_* pcmd = (const unitree_go::msg::dds_::SportModeCmd_*)message;
    const unitree_go::msg::dds_::SportModeCmd_& cmd = *pcmd;

    std::cout << std::fixed;
    std::cout << "mode:" << (int32_t)cmd.mode() << std::endl;
    std::cout << "gait_type:" << (int32_t)cmd.gait_type() << std::endl;
    std::cout << "speed_level:" << (int32_t)cmd.speed_level() << std::endl;
    std::cout << "foot_raise_height:" << cmd.foot_raise_height() << std::endl;
    std::cout << "body_height:" << cmd.body_height() << std::endl;
    std::cout << "position:" << cmd.position()[0] << " " << cmd.position()[1] << std::endl;
    std::cout << "euler:" << cmd.euler()[0] << " " << cmd.euler()[1] << " " << cmd.euler()[2] << std::endl;
    std::cout << "velocity:" << cmd.velocity()[0] << " " << cmd.velocity()[1] << std::endl;
    std::cout << std::endl;
}

void PrintSportModeState(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::SportModeState_" << std::endl;
    const unitree_go::msg::dds_::SportModeState_* pstate = (const unitree_go::msg::dds_::SportModeState_*)message;
    const unitree_go::msg::dds_::SportModeState_& state = *pstate;

    std::cout << std::fixed;
    {
        std::cout << "stamp: #" << std::endl;
        std::cout << "    sec:" << state.stamp().sec() << std::endl;
        std::cout << "    nanosec:" << state.stamp().nanosec() << std::endl;
    }

    std::cout << "error_code:" << (int32_t)state.error_code() << std::endl;
    {
        const unitree_go::msg::dds_::IMUState_& imu = state.imu_state();

        std::cout << "imu_state: #" << std::endl;
        std::cout << "    quaternion:" << imu.quaternion()[0] << " " << imu.quaternion()[1] << " "
            << imu.quaternion()[2] << " " << imu.quaternion()[3] << std::endl;
        std::cout << "    gyroscope:" << imu.gyroscope()[0] << " " << imu.gyroscope()[1] << " "
            << imu.gyroscope()[2] << std::endl;
        std::cout << "    accelerometer:" << imu.accelerometer()[0] << " " << imu.accelerometer()[1] << " "
            << imu.accelerometer()[2] << std::endl;
        std::cout << "    rpy:" << imu.rpy()[0] << " " << imu.rpy()[1] << " "
            << imu.rpy()[2] << std::endl;
        std::cout << "    temperature:" << (int32_t)imu.temperature() << std::endl;
    }
    std::cout << "mode:" << (int32_t)state.mode() << std::endl;
    std::cout << "progress:" << state.progress() << std::endl;
    std::cout << "gait_type:" << (int32_t)state.gait_type() << std::endl;
    std::cout << "foot_raise_height:" << state.foot_raise_height() << std::endl;
    std::cout << "position:" << state.position()[0] << " " << state.position()[1] << std::endl;
    std::cout << "body_height:" << state.body_height() << std::endl;
    std::cout << "velocity:" << state.velocity()[0] << " " << state.velocity()[1] << std::endl;
    std::cout << "yaw_speed:" << state.yaw_speed() << std::endl;
    std::cout << "range_obstacle:" << state.range_obstacle()[0] << " " << state.range_obstacle()[1] << " " << state.range_obstacle()[2] << " " << state.range_obstacle()[3] << std::endl;
    std::cout << "foot_force:" << state.foot_force()[0] << " " << state.foot_force()[1] << std::endl;
    std::cout << "foot_position_body:" << state.foot_position_body()[0] << " " << state.foot_position_body()[1] << " " << state.foot_position_body()[2] << " " << state.foot_position_body()[3] << " " << state.foot_position_body()[4] << " " << state.foot_position_body()[5] << " " << state.foot_position_body()[6] << " " << state.foot_position_body()[7] << " " << state.foot_position_body()[8] << " " << state.foot_position_body()[9] << " " << state.foot_position_body()[10] << " " << state.foot_position_body()[11] << std::endl;
    std::cout << "foot_speed_body:" << state.foot_speed_body()[0] << " " << state.foot_speed_body()[1] << " " << state.foot_speed_body()[2] << " " << state.foot_speed_body()[3] << " " << state.foot_speed_body()[4] << " " << state.foot_speed_body()[5] << " " << state.foot_speed_body()[6] << " " << state.foot_speed_body()[7] << " " << state.foot_speed_body()[8] << " " << state.foot_speed_body()[9] << " " << state.foot_speed_body()[10] << " " << state.foot_speed_body()[11] << std::endl;
    std::cout << std::endl;
}

void PrintLidarState(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::LidarState_" << std::endl;
    const unitree_go::msg::dds_::LidarState_* pstate = (const unitree_go::msg::dds_::LidarState_*)message;
    const unitree_go::msg::dds_::LidarState_& state = *pstate;

    std::cout << std::fixed;
    std::cout << "stamp:" << state.stamp() << std::endl;
    std::cout << "firmware_version:" << state.firmware_version() << std::endl;
    std::cout << "sys_rotation_speed:" << state.sys_rotation_speed() << std::endl;
    std::cout << "com_rotation_speed:" << state.com_rotation_speed() << std::endl;
    std::cout << "error_state:" << (int32_t)state.error_state() << std::endl;
    std::cout << "cloud_frequency:" << state.cloud_frequency() << std::endl;
    std::cout << "cloud_packet_loss_rate:" << state.cloud_packet_loss_rate() << std::endl;
    std::cout << "cloud_size:" << state.cloud_size() << std::endl;
    std::cout << "cloud_scan_num:" << state.cloud_scan_num() << std::endl;
    std::cout << "imu_frequency:" << state.imu_frequency() << std::endl;
    std::cout << "imu_packet_loss_rate:" << state.imu_packet_loss_rate() << std::endl;
    std::cout << "imu_rpy:" << state.imu_rpy()[0] << " " << state.imu_rpy()[1] << " " << state.imu_rpy()[2] << std::endl;
    std::cout << "serial_recv_stamp:" << state.serial_recv_stamp() << std::endl;
    std::cout << "serial_buffer_size:" << state.serial_buffer_size() << std::endl;
    std::cout << "serial_buffer_read:" << state.serial_buffer_read() << std::endl;
    std::cout << std::endl;
}

// void PrintPointCloud2(const void* message)
// {
//     std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
//     std::cout << "#TYPE: sensor_msgs::msg::dds_::PointCloud2_" << std::endl;
//     const sensor_msgs::msg::dds_::PointCloud2_* pcloud = (const sensor_msgs::msg::dds_::PointCloud2_*)message;
//     const sensor_msgs::msg::dds_::PointCloud2_& cloud = *pcloud;

//     std::cout << std::fixed;
//     {
//         const std_msgs::msg::dds_::Header_& header = cloud.header();
//         std::cout << "header: #" << std::endl;
//         std::cout << "    stamp: #" << std::endl;
//         std::cout << "        sec:" << header.stamp().sec() << std::endl;
//         std::cout << "        nanosec:" << header.stamp().nanosec() << std::endl;
//         std::cout << "    frame_id:" << header.frame_id() << std::endl;
//     }

//     std::cout << "height:" << cloud.height() << std::endl;
//     std::cout << "width:" << cloud.width() << std::endl;
//     std::cout << "fields(size):" << cloud.fields().size() << std::endl;
//     std::cout << "is_bigendian:" << cloud.is_bigendian() << std::endl;
//     std::cout << "point_step:" << cloud.point_step() << std::endl;
//     std::cout << "row_step:" << cloud.row_step() << std::endl;
//     std::cout << "data(size):" << cloud.data().size() << std::endl;
//     std::cout << "is_dense:" << cloud.is_dense() << std::endl;

//     std::cout << std::endl;
// }

void PrintHightMap(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::HeightMap_" << std::endl;
    const unitree_go::msg::dds_::HeightMap_* phm = (const unitree_go::msg::dds_::HeightMap_*)message;
    const unitree_go::msg::dds_::HeightMap_& hm = *phm;

    std::cout << std::fixed;
    std::cout << "stamp:" << hm.stamp() << std::endl;
    std::cout << "frame_id:" << hm.frame_id() << std::endl;
    std::cout << "resolution:" << hm.resolution() << std::endl;
    std::cout << "width:" << hm.width() << std::endl;
    std::cout << "height:" << hm.height() << std::endl;
    std::cout << "origin:" << hm.origin()[0] << " " << hm.origin()[1] << std::endl;
    std::cout << "data(size):" << hm.data().size() << std::endl;

    std::cout << std::endl;
}

void PrintUwbState(const void* message)
{
    std::cout << "#TIME: " << GetTimeMillisecondString() << std::endl;
    std::cout << "#TYPE: unitree_go::msg::dds_::UwbState_" << std::endl;
    const unitree_go::msg::dds_::UwbState_* pstate = (const unitree_go::msg::dds_::UwbState_*)message;
    const unitree_go::msg::dds_::UwbState_& state = *pstate;

    std::cout << std::fixed;
    std::cout << "version:" << (int32_t)state.version()[0] << " " << (int32_t)state.version()[1] << std::endl;
    std::cout << "frame_id:" << (int32_t)state.channel() << std::endl;
    std::cout << "joy_mode:" << (int32_t)state.joy_mode() << std::endl;
    std::cout << "orientation_est:" << state.orientation_est() << std::endl;
    std::cout << "pitch_est:" << state.pitch_est() << std::endl;
    std::cout << "distance_est:" << state.distance_est()<< std::endl;
    std::cout << "yaw_est:" << state.yaw_est()<< std::endl;
    std::cout << "tag_roll:" << state.tag_roll()<< std::endl;
    std::cout << "tag_pitch:" << state.tag_pitch()<< std::endl;
    std::cout << "tag_yaw:" << state.tag_yaw()<< std::endl;
    std::cout << "base_roll:" << state.base_roll()<< std::endl;
    std::cout << "base_pitch:" << state.base_pitch()<< std::endl;
    std::cout << "base_yaw:" << state.base_yaw()<< std::endl;
    std::cout << "joystick:" << state.joystick()[0] << " " << state.joystick()[1] << std::endl;
    std::cout << "error_state:" << (int32_t)state.error_state()<< std::endl;
    std::cout << "buttons:" << (int32_t)state.buttons()<< std::endl;
    std::cout << "enabled_from_app:" << (int32_t)state.enabled_from_app()<< std::endl;
    std::cout << std::endl;
}

std::map<std::string,DdsMessageHandler> __GlobalTopicMapper;

void InitGlobalTopicMapper()
{
    __GlobalTopicMapper.insert(std::make_pair(TOPIC_LOW_CMD, std::bind(PrintLowCmd, std::placeholders::_1)));
    __GlobalTopicMapper.insert(std::make_pair(TOPIC_LOW_STATE, std::bind(PrintLowState, std::placeholders::_1)));
    __GlobalTopicMapper.insert(std::make_pair(TOPIC_LF_LOW_STATE, std::bind(PrintLowState, std::placeholders::_1)));
    __GlobalTopicMapper.insert(std::make_pair(TOPIC_SPORT_MODE_CMD, std::bind(PrintSportModeCmd, std::placeholders::_1)));
    __GlobalTopicMapper.insert(std::make_pair(TOPIC_SPORT_MODE_STATE, std::bind(PrintSportModeState, std::placeholders::_1)));
    __GlobalTopicMapper.insert(std::make_pair(TOPIC_LF_SPORT_MODE_STATE, std::bind(PrintSportModeState, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_LIDAR_STATE, std::bind(PrintLidarState, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_LIDAR_CLOUD, std::bind(PrintPointCloud2, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_LIDAR_VOXEL_MAP, std::bind(PrintPointCloud2, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_LIDAR_HIGHT_MAP, std::bind(PrintPointCloud2, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_LIDAR_HIGHT_MAP, std::bind(PrintPointCloud2, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_LIDAR_HIGHT_MAP_ARR, std::bind(PrintHightMap, std::placeholders::_1)));
    // __GlobalTopicMapper.insert(std::make_pair(TOPIC_UWB_STATE, std::bind(PrintUwbState, std::placeholders::_1)));
}

void SupportTopic()
{
    std::cout << "Current Support Topics:" << std::endl;

    std::map<std::string,DdsMessageHandler>::const_iterator iter;
    for (iter = __GlobalTopicMapper.begin(); iter != __GlobalTopicMapper.end(); ++iter)
    {
        std::cout << "  " << iter->first << std::endl;
    }

    std::cout << std::endl;
}

void Usage()
{
    std::cout << "Usage:" << std::endl;
    std::cout << "go2_sub -t topic [-c command] [-i sampleInterval(second)]" << std::endl;
    std::cout << "Option:" << std::endl;
    std::cout << "  -t    topic to subscribe" << std::endl;
    std::cout << "  -c    command. sub or hz. default hz" << std::endl;
    std::cout << "  -i    sample interval in second. default 1" << std::endl;
    std::cout << "  -h    show this help message" << std::endl;
    std::cout << std::endl;

    SupportTopic();

    exit(1);
}

int main(int argc, char** argv)
{
    int32_t sampleInterval = HZSampler::SAMPLE_ITERVAL;
    std::string command = "hz";
    std::string topic;

    InitGlobalTopicMapper();

    const char stropt[] = "c:i:t:h";

    int32_t ch; 
    while ((ch = getopt(argc, argv, stropt)) != -1) 
    {   
        switch (ch)
        {   
        case 'c':
            command = optarg;
            break;
        case 'i':
            sampleInterval = StringTo<int32_t>(optarg);
            break;
        case 't':
            topic = optarg;
            break;
        case 'h':
            Usage();
        }   
    }

    if (command != "hz" && command != "sub")
    {
        std::cout << "Command error:" << command << std::endl;
        Usage();
    }

    if (topic.empty())
    {
        std::cout << "Topic has not set." << std::endl;
        Usage();
    }

    std::map<std::string,DdsMessageHandler>::const_iterator iter = __GlobalTopicMapper.find(topic);
    if (iter == __GlobalTopicMapper.end())
    {
        std::cout << "Topic is not support:" << topic << std::endl;
        SupportTopic();
        exit (1);
    }

    unitree::common::DdsEasyModel dm;

    try
    {
        std::string configFile = OsHelper::Instance()->GetProcessDirectory() + UT_DDS_PARAMETER_CONFIG_FILENAME;

        if (ExistFile(configFile))
        {
            dm.Init();
        }
        else
        {
            dm.Init(0);
        }
    }
    catch (const Exception& e)
    {
        std::cout << "dm init error" << std::endl;
        return 2;
    }

    DdsMessageHandler handler;

    if (command == "hz")
    {
        Sampler.Init(sampleInterval);
        handler = std::bind(SampleHandler, std::placeholders::_1);
    }
    else
    {
        handler = iter->second;
    }

    if (topic == TOPIC_LOW_CMD)
    {
        dm.SetTopic<unitree_go::msg::dds_::LowCmd_>(topic, handler);
    }
    else if (topic == TOPIC_LOW_STATE || topic == TOPIC_LF_LOW_STATE)
    {
        dm.SetTopic<unitree_go::msg::dds_::LowState_>(topic, handler);
    }
    else if (topic == TOPIC_SPORT_MODE_CMD)
    {
        dm.SetTopic<unitree_go::msg::dds_::SportModeCmd_>(topic, handler);
    }
    else if (topic == TOPIC_SPORT_MODE_STATE || topic == TOPIC_LF_SPORT_MODE_STATE)
    {
        dm.SetTopic<unitree_go::msg::dds_::SportModeState_>(topic, handler);
    }
    else if (topic == TOPIC_LIDAR_STATE)
    {
        dm.SetTopic<unitree_go::msg::dds_::LidarState_>(topic, handler);
    }
    // else if (topic == TOPIC_LIDAR_CLOUD || topic == TOPIC_LIDAR_VOXEL_MAP || topic == TOPIC_LIDAR_HIGHT_MAP)
    // {
    //     dm.SetTopic<sensor_msgs::msg::dds_::PointCloud2_>(topic, handler);
    // }
    else if (topic == TOPIC_LIDAR_HIGHT_MAP_ARR)
    {
        dm.SetTopic<unitree_go::msg::dds_::HeightMap_>(topic, handler);
    }
    else if (topic == TOPIC_UWB_STATE)
    {
        dm.SetTopic<unitree_go::msg::dds_::UwbState_>(topic, handler);
    }

    while (true)
    {
        sleep(10);
    }

    return 0;
}
