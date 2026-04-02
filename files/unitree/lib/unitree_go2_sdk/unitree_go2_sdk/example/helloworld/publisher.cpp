#include "unitree/common/dds/dds_easy_model.hpp"
#include "HelloWorldData.hpp"

#define TOPIC "TopicHelloWorld"

int main()
{
    unitree::common::DdsEasyModel dm;

    dm.Init(0);
    dm.SetTopic<HelloWorldData::Msg>(TOPIC);

    while (true)
    {
        //unitree::common::Timer tmr;

        HelloWorldData::Msg msg(unitree::common::GetCurrentTimeMillisecond(), "HelloWorld.");
        
        if (dm.WriteMessage<HelloWorldData::Msg>(TOPIC, msg, 1000))
        {
            std::cout << "Write Message: [" << msg.userID() << ", " << msg.message() << "]" << std::endl;
        }
        else
        {
            std::cout << "WriteMessage error" << std::endl;
        }

        sleep(1);

        //std::cout << "Cost:" << tmr.Stop() << std::endl;
    }

    return 0;
}
