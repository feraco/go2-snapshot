# Introduction to Unitree Humanoid

## Preparation of Hardware

1. Zero Position before Power On!
2. RC Key function:

   * `L2-A`: Change Keyframe
   * `L2-B`: Enter Damping Mode

## Preparation of Software

1. Set Network of Host

    ![network](images/network.png)

2. Test connection between Host and Robot

    ping 192.168.123.161

3. Install [dds_utils_library](http://192.168.1.102/jihui.wang/dds_utils_library)

    ```shell
    cd dds_utils_library
    sudo ./install.sh
    ```

4. Install [unitree_dds_idl](http://192.168.1.102/Zhongkai/unitree_dds_idl)

    ```shell
    cd unitree_dds_idl/go2/idl
    sudo ./cxx_gen.sh
    ```

5. Set `NetworkInterface[@name]` in `dds_utils_library/example/config/cyclonedds.xml` file using `ifconfig`
6. Build examples of dds_utils_library

    ```shell
    cd dds_utils_library
    mkdir build && cd build
    cmake ..
    make
    ```

7. Copy `cyclonedds.xml` and `dds_parameter.json` to the same directory of executable (`dds_utils_library/build`)
8. Run the demo. <span style="color:red">**Note: This demo will control right_hip_pitch_joint position to -0.5rad!!!**</span>

    ```shell
    cd dds_utils_library/build
    ./humanoid
    ```

## Joint Definition (Humanoid)

![motor](images/motor.png.png)

| Joint Name in URDF    | Motor ID | Servo Mode                              | Stop Mode | Abbreviation in SDK |
| --------------------- | -------- | --------------------------------------- | --------- | ------------------- |
| left_hip_yaw_joint    | 7        | 0x0A                                    | 0x00      | l_leg_hpz           |
| left_hip_roll_joint   | 3        | 0x0A                                    | 0x00      | l_leg_hpx           |
| left_hip_pitch_joint  | 4        | 0x0A                                    | 0x00      | l_leg_hpy           |
| left_knee_joint       | 5        | 0x0A                                    | 0x00      | l_leg_kny           |
| left_ankle_joint      | 10       | <span style="color:red">**0x01**</span> | 0x00      | l_leg_aky           |
| right_hip_yaw_joint   | 8        | 0x0A                                    | 0x00      | r_leg_hpz           |
| right_hip_roll_joint  | 0        | 0x0A                                    | 0x00      | r_leg_hpx           |
| right_hip_pitch_joint | 1        | 0x0A                                    | 0x00      | r_leg_hpy           |
| right_knee_joint      | 2        | 0x0A                                    | 0x00      | r_leg_kny           |
| right_ankle_joint     | 11       | <span style="color:red">**0x01**</span> | 0x00      | r_leg_aky           |
| torso_joint           | 6        | 0x0A                                    | 0x00      | torso_toz           |

Note: The file `dds_utils_library/example/humanoid/joint_index.h` create these definition.

## API of Class `DdsEasyModel`

* `Init(...)`
* `SetTopic(...)`
* `WriteMessage(...)`

## DDS Tools

Python binding for Eclipse Cyclone DDS

```shell
pip install cyclonedds
```

---
---

## Some Important Msg Format

LowCmd.msg

```msg
uint8[2] head
uint8 level_flag
uint8 frame_reserve
uint32[2] sn
uint32[2] version
uint16 bandwidth
MotorCmd[20] motor_cmd
BmsCmd bms_cmd
uint8[40] wireless_remote
uint8[12] led
uint8[2] fan
uint8 gpio
uint32 reserve
uint32 crc
```

MotorCmd.msg

```msg
uint8 mode
float32 q
float32 dq
float32 tau
float32 kp
float32 kd
uint32[3] reserve
```

LowState.msg

```msg
uint8[2] head
uint8 level_flag
uint8 frame_reserve
uint32[2] sn
uint32[2] version
uint16 bandwidth
IMUState imu_state
MotorState[20] motor_state
BmsState bms_state
int16[4] foot_force
int16[4] foot_force_est
uint32 tick
uint8[40] wireless_remote
uint8 bit_flag
float32 adc_reel
int8 temperature_ntc1
int8 temperature_ntc2
float32 power_v
float32 power_a
uint16[4] fan_frequency
uint32 reserve
uint32 crc
```

IMUState.msg

```msg
float32[4] quaternion
float32[3] gyroscope
float32[3] accelerometer
float32[3] rpy
int8 temperature
```

MotorState.msg

```msg
uint8 mode
float32 q
float32 dq
float32 ddq
float32 tau_est
float32 q_raw
float32 dq_raw
float32 ddq_raw
int8 temperature
uint32 lost
uint32[2] reserve
```
