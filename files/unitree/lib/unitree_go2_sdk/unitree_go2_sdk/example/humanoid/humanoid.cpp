// msg
#include <unitree/go2_idl/LowCmd_.hpp>
#include <unitree/go2_idl/LowState_.hpp>
// dds
#include <unitree/common/dds/dds_easy_model.hpp>
#include <unitree/common/thread/thread.hpp>
#include <iostream>

#include "joint_index.h"
#include "unitree_legged_sdk/comm.h"

using namespace unitree;
using namespace unitree::common;
using namespace UNITREE_LEGGED_SDK;

#define TOPIC_LOWCMD "rt/lowcmd"
#define TOPIC_LOWSTATE "rt/lowstate"

class Custom {
 public:
  Custom() { InitLowCmd(); }

  void InitLowCmd();
  void InitDdsModel();

  void LowStateMessageHandler(const void* messages);
  void LowCmdwriteHandler();

  /*DDS*/
  DdsEasyModel ddsModel;
  ThreadPtr lowCmdWriteThreadPtr;
  unitree_go::msg::dds_::LowCmd_ cmd;
  unitree_go::msg::dds_::LowState_ state;

  LowCmd low_cmd = {0};
  LowState low_state = {0};

  int motiontime = 0;
  float dt = 0.002;  // 0.001~0.01
};

void dds2Imu(unitree_go::msg::dds_::IMUState_& dds, IMU& raw) {
  memcpy(&raw.quaternion[0], &dds.quaternion()[0], 16);
  memcpy(&raw.gyroscope[0], &dds.gyroscope()[0], 12);
  memcpy(&raw.accelerometer[0], &dds.accelerometer()[0], 12);
  memcpy(&raw.rpy[0], &dds.rpy()[0], 12);

  raw.temperature = dds.temperature();
}

void dds2BmsState(unitree_go::msg::dds_::BmsState_& dds, BmsState& raw) {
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

void dds2MotorState(std::array<unitree_go::msg::dds_::MotorState_, 20>& dds,
                    MotorState* raw) {
  for (int i = 0; i < 20; i++) {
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
    raw[i].lost = state.lost();

    memcpy(&raw[i].reserve[0], &state.reserve()[0], 8);
  }
}

void dds2LowState(unitree_go::msg::dds_::LowState_& dds, LowState& raw) {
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

  raw.bitFlag = dds.bit_flag();
  raw.adcReel = dds.adc_reel();
  raw.temperatureNTC1 = dds.temperature_ntc1();
  raw.temperatureNTC2 = dds.temperature_ntc2();
  raw.powerV = dds.power_v();
  raw.powerA = dds.power_a();
  memcpy(&raw.fanFrequency[0], &dds.fan_frequency()[0], 8);

  raw.reserve = dds.reserve();
  raw.crc = dds.crc();
}

void motorCmd2Dds(MotorCmd* raw,
                  std::array<unitree_go::msg::dds_::MotorCmd_, 20>& dds) {
  for (int i = 0; i < 20; i++) {
    dds[i].mode(raw[i].mode);
    dds[i].q(raw[i].q);
    dds[i].dq(raw[i].dq);
    dds[i].tau(raw[i].tau);
    dds[i].kp(raw[i].Kp);
    dds[i].kd(raw[i].Kd);

    memcpy(&dds[i].reserve()[0], &raw[i].reserve[0], 12);
  }
}

void bmsCmd2Dds(BmsCmd& raw, unitree_go::msg::dds_::BmsCmd_& dds) {
  dds.off(raw.off);

  memcpy(&dds.reserve()[0], &raw.reserve[0], 3);
}

void lowCmd2Dds(LowCmd& raw, unitree_go::msg::dds_::LowCmd_& dds) {
  memcpy(&dds.head()[0], &raw.head[0], 2);

  dds.level_flag(raw.levelFlag);
  dds.frame_reserve(raw.frameReserve);

  memcpy(&dds.sn()[0], &raw.SN[0], 8);
  memcpy(&dds.version()[0], &raw.version[0], 8);

  dds.bandwidth(raw.bandWidth);

  motorCmd2Dds(&raw.motorCmd[0], dds.motor_cmd());
  bmsCmd2Dds(raw.bms, dds.bms_cmd());

  memcpy(&dds.wireless_remote()[0], &raw.wirelessRemote[0], 40);

  memcpy(&dds.led()[0], &raw.led[0], 12);
  memcpy(&dds.fan()[0], &raw.fan[0], 2);
  dds.gpio(raw.gpio);

  dds.reserve(raw.reserve);
  dds.crc(raw.crc);
}

uint32_t crc32_core(uint32_t* ptr, uint32_t len) {
  uint32_t xbit = 0;
  uint32_t data = 0;
  uint32_t CRC32 = 0xFFFFFFFF;
  const uint32_t dwPolynomial = 0x04c11db7;
  for (uint32_t i = 0; i < len; i++) {
    xbit = 1 << 31;
    data = ptr[i];
    for (uint32_t bits = 0; bits < 32; bits++) {
      if (CRC32 & 0x80000000) {
        CRC32 <<= 1;
        CRC32 ^= dwPolynomial;
      } else
        CRC32 <<= 1;
      if (data & xbit) CRC32 ^= dwPolynomial;

      xbit >>= 1;
    }
  }
  return CRC32;
}

void Custom::InitDdsModel() {
  ddsModel.Init();
  ddsModel.SetTopic<unitree_go::msg::dds_::LowCmd_>(TOPIC_LOWCMD);
  ddsModel.SetTopic<unitree_go::msg::dds_::LowState_>(
      TOPIC_LOWSTATE,
      std::bind(&Custom::LowStateMessageHandler, this, std::placeholders::_1), 1);
  lowCmdWriteThreadPtr = CreateRecurrentThreadEx(
      "writebasiccmd", UT_CPU_ID_NONE, 2000, &Custom::LowCmdwriteHandler, this);
}

void Custom::InitLowCmd() {
  std::array<uint8_t, 2>& head = cmd.head();
  head[0] = 0xFE;
  head[1] = 0xEF;

  cmd.level_flag(0xFF);
  cmd.frame_reserve(0);
  cmd.bandwidth(0);
  cmd.gpio(0);

  std::array<unitree_go::msg::dds_::MotorCmd_, 20>& motorCmd = cmd.motor_cmd();

  for (int i = 0; i < 20; i++) {
    unitree_go::msg::dds_::MotorCmd_& mc = motorCmd[i];

    if (i == l_leg_aky || i == r_leg_aky)
      // take care servo mode of l_leg_aky and r_leg_aky
      mc.mode(0x01);
    else
      mc.mode(0x0A);
    mc.q(PosStopF);
    mc.kp(0);
    mc.dq(VelStopF);
    mc.kd(0);
    mc.tau(0);

    if (i == l_leg_aky || i == r_leg_aky)
      // take care servo mode of l_leg_aky and r_leg_aky
      low_cmd.motorCmd[i].mode = (0x01);
    else
      low_cmd.motorCmd[i].mode = (0x0A);
    low_cmd.motorCmd[i].q = (PosStopF);
    low_cmd.motorCmd[i].Kp = (0);
    low_cmd.motorCmd[i].dq = (VelStopF);
    low_cmd.motorCmd[i].Kd = (0);
    low_cmd.motorCmd[i].tau = (0);
  }

  low_cmd.levelFlag = 0xFF;
}

void Custom::LowStateMessageHandler(const void* message) {
  // Get the state of robot
  state = *(unitree_go::msg::dds_::LowState_*)message;
  // Print state...
  auto imu_data = state.imu_state();
  std::cout << "[IMU] gyroscope = " << imu_data.gyroscope()[0] << ", "
            << imu_data.gyroscope()[1] << ", " << imu_data.gyroscope()[2]
            << std::endl;
}

double jointLinearInterpolation(double initPos, double targetPos, double rate) {
  double p;
  rate = std::min(std::max(rate, 0.0), 1.0);
  p = initPos * (1 - rate) + targetPos * rate;
  return p;
}

void Custom::LowCmdwriteHandler() {
  motiontime++;
  std::array<unitree_go::msg::dds_::MotorCmd_, 20>& motorCmd = cmd.motor_cmd();
  std::array<unitree_go::msg::dds_::MotorState_, 20>& motorState =
      state.motor_state();

  dds2MotorState(state.motor_state(), &low_state.motorState[0]);

  // Set the right_hip_pitch_joint(r_leg_hpy) target position
  float target_pos_r_leg_hpy(-0.5f);
  if (motiontime >= 0) {
    float torque =
        (target_pos_r_leg_hpy - low_state.motorState[r_leg_hpy].q) * 10.0f +
        (0.f - low_state.motorState[r_leg_hpy].dq) * 1.0f;
    if (torque > 50.0f) torque = 50.0f;
    if (torque < -50.0f) torque = -50.0f;

    low_cmd.motorCmd[r_leg_hpy].q = target_pos_r_leg_hpy;
    low_cmd.motorCmd[r_leg_hpy].dq = 0;
    low_cmd.motorCmd[r_leg_hpy].Kp = 7;
    low_cmd.motorCmd[r_leg_hpy].Kd = 1;
    low_cmd.motorCmd[r_leg_hpy].tau = torque;
  }

  low_cmd.crc = crc32_core((uint32_t*)&low_cmd, (sizeof(LowCmd) >> 2) - 1);

  lowCmd2Dds(low_cmd, cmd);
  // Send commands
  ddsModel.WriteMessage<unitree_go::msg::dds_::LowCmd_>(TOPIC_LOWCMD, cmd);
}

int main(void) {
  Custom custom;
  custom.InitDdsModel();

  while (1) {
    sleep(10);
  };

  return 0;
}
