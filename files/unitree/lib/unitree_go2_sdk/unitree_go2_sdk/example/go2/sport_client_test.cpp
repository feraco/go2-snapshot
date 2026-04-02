#include <unitree/robot/client/client.hpp>
#include <unitree/robot/go2/sport/sport_client.hpp>
// #include <rclcpp/rclcpp.hpp>

int main()
{
  unitree::robot::ChannelFactory::Instance()->Init(0, "enx0826ae3e0542");

  unitree::robot::SportClient sc;
  sc.SetTimeout(10.0f);
  sc.Init();

  while (true)
  {
    
    int32_t ret = sc.Move(0.5, 0.0, 0.8);
    std::cout << "call move ret:" << ret << std::endl;
    sleep(1);
  }

    return 0;
}
