#include "unitree/common/dds/dds_easy_model.hpp"
#include "HelloWorldData.hpp"

#define TOPIC "TopicHelloWorld"

void MessageHandler(const void* message)
{
    const HelloWorldData::Msg* pmsg = (const HelloWorldData::Msg*)message;
    std::cout << "Do Message Here: [" << pmsg->userID() << ", " << pmsg->message() << "]" << std::endl;
    std::cout << "Current:" << unitree::common::GetCurrentTimeMillisecond() << std::endl;
}

int main()
{
    unitree::common::DdsEasyModel dm;

    dm.Init(0);
    dm.SetTopic<HelloWorldData::Msg>(TOPIC, std::bind(MessageHandler, std::placeholders::_1));

    while (true)
    {
        sleep(1);
    }

    return 0;
}
