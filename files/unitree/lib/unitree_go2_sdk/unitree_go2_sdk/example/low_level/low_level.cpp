#include <math.h>
#include <iostream>
#include <stdio.h>
#include <stdint.h>
#include "comm.h"
#include "quadruped.h"
#include "unitree/go2_idl/LowState_.hpp"
#include "unitree/go2_idl/LowCmd_.hpp"
#include "unitree/common/thread/thread.hpp"
// #include "unitree/common/dds/dds_easy_model.hpp"
#include <unitree/robot/channel/channel_publisher.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>
#include <unitree/common/time/time_tool.hpp>

using namespace unitree::common;
using namespace unitree::robot;
using namespace UNITREE_LEGGED_SDK;

#define TOPIC_LOWCMD "rt/lowcmd"
#define TOPIC_LOWSTATE "rt/lowstate"

class Custom
{
public:
    Custom(uint8_t level)
    {
        InitLowCmd();
    }
    void UDPRecv();
    void UDPSend();
    void RobotControl();
    void InitLowCmd();
    void InitDdsModel(const std::string& networkInterface = "");
    void LowStateMessageHandler(const void* messages);
    void LowCmdwriteHandler();

    /*DDS*/
    // DdsEasyModel ddsModel;
    ChannelPublisherPtr<unitree_go::msg::dds_::LowCmd_> lowcmd_publisher;
    ChannelSubscriberPtr<unitree_go::msg::dds_::LowState_> lowstate_subscriber;
    ThreadPtr lowCmdWriteThreadPtr;
    unitree_go::msg::dds_::LowCmd_ cmd;
    unitree_go::msg::dds_::LowState_ state;
    LowCmd low_cmd = {0};
    LowState low_state = {0};
    float qInit[3] = {0};
    float qDes[3] = {0};
    float sin_mid_q[3] = {0.0, 1.2, -2.0};
    float Kp[3] = {0};
    float Kd[3] = {0};
    double time_consume = 0;
    int rate_count = 0;
    int sin_count = 0;
    int motiontime = 0;
    float dt = 0.002; // 0.001~0.01
};

void dds2Imu(unitree_go::msg::dds_::IMUState_& dds, IMU& raw)
{
    memcpy(&raw.quaternion[0], &dds.quaternion()[0], 16);
    memcpy(&raw.gyroscope[0], &dds.gyroscope()[0], 12);
    memcpy(&raw.accelerometer[0], &dds.accelerometer()[0], 12);
    memcpy(&raw.rpy[0], &dds.rpy()[0], 12);

    raw.temperature = dds.temperature();
}

void dds2BmsState(unitree_go::msg::dds_::BmsState_& dds, BmsState& raw)
{
    raw.version_h = dds.version_high();
    raw.version_l = dds.version_low();
    raw.bms_status = dds.status();
    raw.SOC = dds.soc();
    raw.current = dds.current();
    raw.cycle = dds.cycle();

    memcpy(&raw.BQ_NTC[0], &dds.bq_ntc()[0], 2);
    memcpy(&raw.MCU_NTC[0], &dds.mcu_ntc()[0], 2);
    memcpy(&raw.cell_vol[0], &dds.cell_vol()[0], 30);
}

void dds2MotorState(std::array<unitree_go::msg::dds_::MotorState_, 20>& dds, MotorState* raw)
{
    for(int i = 0; i<20; i++)
    {
        unitree_go::msg::dds_::MotorState_& state = dds[i];

        raw[i].mode = state.mode();
        raw[i].q = state.q();
        raw[i].dq = state.dq();
        raw[i].ddq = state.ddq();
        raw[i].tauEst = state.tau_est();
        raw[i].q_raw = state.q_raw();
        raw[i].dq_raw = state.dq_raw();
        raw[i].ddq_raw = state.ddq_raw();
        raw[i].temperature = state.temperature();
        raw[i].lost = state.lost();           // go2

        memcpy(&raw[i].reserve[0], &state.reserve()[0], 8);
    }
}

void dds2LowState(unitree_go::msg::dds_::LowState_& dds, LowState& raw)
{
    memcpy(&raw.head[0], &dds.head()[0], 2);

    raw.levelFlag = dds.level_flag();
    raw.frameReserve = dds.frame_reserve();

    memcpy(&raw.SN[0], &dds.sn()[0], 8);
    memcpy(&raw.version[0], &dds.version()[0], 8);

	  raw.bandWidth = dds.bandwidth();

    dds2Imu(dds.imu_state(), raw.imu);
    dds2MotorState(dds.motor_state(), &raw.motorState[0]);
    dds2BmsState(dds.bms_state(), raw.bms);

    memcpy(&raw.footForce[0], &dds.foot_force()[0], 8);
    memcpy(&raw.footForceEst[0], &dds.foot_force_est()[0], 8);

    raw.tick = dds.tick();
    memcpy(&raw.wirelessRemote[0], &dds.wireless_remote()[0], 40);

    raw.bitFlag = dds.bit_flag();           // go2
    raw.adcReel = dds.adc_reel();
    raw.temperatureNTC1 = dds.temperature_ntc1();
    raw.temperatureNTC2 = dds.temperature_ntc2();
    raw.powerV = dds.power_v();
    raw.powerA = dds.power_a();
    memcpy(&raw.fanFrequency[0], &dds.fan_frequency()[0], 8);

	  raw.reserve = dds.reserve();
    raw.crc = dds.crc();
}

void motorCmd2Dds(MotorCmd* raw, std::array<unitree_go::msg::dds_::MotorCmd_, 20>& dds)
{
    for(int i = 0; i<20; i++)
    {
        dds[i].mode(raw[i].mode);
        dds[i].q(raw[i].q);
        dds[i].dq(raw[i].dq);
        dds[i].tau(raw[i].tau);
        dds[i].kp(raw[i].Kp);
        dds[i].kd(raw[i].Kd);

        memcpy(&dds[i].reserve()[0], &raw[i].reserve[0], 12);
    }
}

void bmsCmd2Dds(BmsCmd& raw, unitree_go::msg::dds_::BmsCmd_& dds)
{
    dds.off(raw.off);

    memcpy(&dds.reserve()[0], &raw.reserve[0], 3);
}

void lowCmd2Dds(LowCmd& raw, unitree_go::msg::dds_::LowCmd_& dds)
{
    memcpy(&dds.head()[0], &raw.head[0], 2);

    dds.level_flag(raw.levelFlag);
    dds.frame_reserve(raw.frameReserve);

    memcpy(&dds.sn()[0], &raw.SN[0], 8);
    memcpy(&dds.version()[0], &raw.version[0], 8);

	  dds.bandwidth(raw.bandWidth);

    motorCmd2Dds(&raw.motorCmd[0], dds.motor_cmd());
    bmsCmd2Dds(raw.bms, dds.bms_cmd());

    memcpy(&dds.wireless_remote()[0], &raw.wirelessRemote[0], 40);

    memcpy(&dds.led()[0], &raw.led[0], 12);  // go2
    memcpy(&dds.fan()[0], &raw.fan[0], 2);
    dds.gpio(raw.gpio);    // go2

	dds.reserve(raw.reserve);
    dds.crc(raw.crc);
}

uint32_t crc32_core(uint32_t* ptr, uint32_t len)
{
    uint32_t xbit = 0;
    uint32_t data = 0;
    uint32_t CRC32 = 0xFFFFFFFF;
    const uint32_t dwPolynomial = 0x04c11db7;
    for (uint32_t i = 0; i < len; i++)
    {
        xbit = 1 << 31;
        data = ptr[i];
        for (uint32_t bits = 0; bits < 32; bits++)
        {
            if (CRC32 & 0x80000000)
            {
                CRC32 <<= 1;
                CRC32 ^= dwPolynomial;
            }
            else
                CRC32 <<= 1;
            if (data & xbit)
                CRC32 ^= dwPolynomial;

            xbit >>= 1;
        }
    }
    return CRC32;
}

void Custom::InitDdsModel(const std::string& networkInterface)
{
    ChannelFactory::Instance()->Init(0, networkInterface);
    lowcmd_publisher.reset(new ChannelPublisher<unitree_go::msg::dds_::LowCmd_>(TOPIC_LOWCMD));
    lowstate_subscriber.reset(new ChannelSubscriber<unitree_go::msg::dds_::LowState_>(TOPIC_LOWSTATE));
    
    lowcmd_publisher->InitChannel();
    lowCmdWriteThreadPtr = CreateRecurrentThreadEx("writebasiccmd", UT_CPU_ID_NONE, 2000, &Custom::LowCmdwriteHandler, this);
    lowstate_subscriber->InitChannel(std::bind(&Custom::LowStateMessageHandler, this, std::placeholders::_1), 1);
}

void Custom::InitLowCmd()
{
    low_cmd.head[0] = 0xFE;
    low_cmd.head[1] = 0xEF;
    low_cmd.levelFlag = 0xFF;
    low_cmd.gpio = 0;

    for(int i=0; i<20; i++){
        low_cmd.motorCmd[i].mode = (0x01);   // motor switch to servo (PMSM) mode
        low_cmd.motorCmd[i].q = (PosStopF);
        low_cmd.motorCmd[i].Kp = (0);
        low_cmd.motorCmd[i].dq = (VelStopF);
        low_cmd.motorCmd[i].Kd = (0);
        low_cmd.motorCmd[i].tau = (0);
    }

    low_cmd.levelFlag = 0xFF;
}

void Custom::LowStateMessageHandler(const void* message)
{
    state = *(unitree_go::msg::dds_::LowState_*)message;
}

double jointLinearInterpolation(double initPos, double targetPos, double rate)
{
    double p;
    rate = std::min(std::max(rate, 0.0), 1.0);
    p = initPos * (1 - rate) + targetPos * rate;
    return p;
}

void Custom::LowCmdwriteHandler()
{
    motiontime++;

    for(int i=0; i<12; i++){
      printf("%f ", state.motor_state()[i].q());
    }
    printf("\n");

    // if( motiontime >= 100){
    if (motiontime >= 0){
        // first, get record initial position
        if (motiontime >= 0 && motiontime < 20){
            qInit[0] = state.motor_state()[FR_0].q();
            qInit[1] = state.motor_state()[FR_1].q();
            qInit[2] = state.motor_state()[FR_2].q();
        }
        // second, move to the origin point of a sine movement with Kp Kd
        if (motiontime >= 10 && motiontime < 400) {
            rate_count++;
            double rate = rate_count / 200.0; // needs count to 200
            Kp[0] = 5.0; Kp[1] = 5.0; Kp[2] = 5.0;
            Kd[0] = 1.0; Kd[1] = 1.0; Kd[2] = 1.0;

            qDes[0] = jointLinearInterpolation(qInit[0], sin_mid_q[0], rate);
            qDes[1] = jointLinearInterpolation(qInit[1], sin_mid_q[1], rate);
            qDes[2] = jointLinearInterpolation(qInit[2], sin_mid_q[2], rate);
        }
        double sin_joint1, sin_joint2;
        // last, do sine wave
        float freq_Hz = 1;
        // float freq_Hz = 5;
        float freq_rad = freq_Hz * 2 * M_PI;
        float t = dt * sin_count;
        if (motiontime >= 400){
            sin_count++;
            sin_joint1 = 0.6 * sin(t * freq_rad);
            sin_joint2 = -0.9 * sin(t * freq_rad);
            qDes[0] = sin_mid_q[0];
            qDes[1] = sin_mid_q[1] + sin_joint1;
            qDes[2] = sin_mid_q[2] + sin_joint2;
        }

        low_cmd.motorCmd[FR_2].q = qDes[2];
        low_cmd.motorCmd[FR_2].dq = 0;
        low_cmd.motorCmd[FR_2].Kp = Kp[2];
        low_cmd.motorCmd[FR_2].Kd = Kd[2];
        low_cmd.motorCmd[FR_2].tau = 0;
    }
    low_cmd.crc = crc32_core((uint32_t *)&low_cmd, (sizeof(LowCmd)>>2)-1);

    lowCmd2Dds(low_cmd, cmd);
    lowcmd_publisher->Write(cmd);

}

int main(int argc, const char** argv)
{
    if (argc < 2)
    {
      std::cout << "Usage: " << argv[0] << " networkInterface" << std::endl;
      exit(-1); 
    }

    Custom custom(LOWLEVEL);
    custom.InitDdsModel(argv[1]);

    while (1)
    {
        sleep(10);
    };

    return 0;
}
