#include "unitree/common/dds/dds_easy_model.hpp"
#include <unitree/robot/channel/channel_subscriber.hpp>
#include <unitree/robot/go2/sport/sport_client.hpp>
#include "unitree/go2_idl/SportModeState_.hpp"

#define TOPIC "rt/sportmodestate"

using namespace std;
using namespace unitree::robot;
using namespace unitree::common;

std::shared_ptr<unitree::robot::SportClient> sc;

void MessageHandler(const void* message)
{
    // // unitree_go::msg::SportModeCmd
    const unitree_go::msg::dds_::SportModeState_* pmsg = (const unitree_go::msg::dds_::SportModeState_*)message;
    
    float anglur = pmsg->yaw_speed();
    std::array<float, 2> vel = pmsg->velocity();
    // float vy = pmsg->velocity[1];
    int32_t ret = sc->Move(vel[0], vel[1], anglur);
    std::cout << "call move ret:" << ret << std::endl;
    // std::cout << "3" << std::endl;


    // std::cout << "Current:" << unitree::common::GetCurrentTimeMillisecond() << std::endl;

}

int main()
{
    std::cout << "1:" << std::endl;
    unitree::robot::ChannelFactory::Instance()->Init(0, "enx0826ae3e0542");

    sc.reset(new unitree::robot::SportClient());

    sc->SetTimeout(10.0f);
    sc->Init();

/*
    std::cout << "2:" << std::endl;
    unitree::common::DdsEasyModel dem;
    dem.Init(0);
    dem.SetTopic<unitree_go::msg::dds_::SportModeCmd_>(TOPIC, std::bind(MessageHandler, std::placeholders::_1));
*/
    // ChannelFactory::Instance()->Init(0);
    ChannelSubscriberPtr<unitree_go::msg::dds_::SportModeState_> subscriber = ChannelSubscriberPtr<unitree_go::msg::dds_::SportModeState_>  \
        (new ChannelSubscriber<unitree_go::msg::dds_::SportModeState_>(TOPIC));

    subscriber->InitChannel(std::bind(MessageHandler, std::placeholders::_1), 10);   
    sleep(5);
    subscriber->CloseChannel(); 
    while (true)
    {
        sleep(1);
    }

    return 0;
}
