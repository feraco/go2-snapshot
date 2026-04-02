#include "unitree/common/dds/dds_easy_model.hpp"
#include "unitree/go2_idl/WirelessController_.hpp"

#define TOPIC_WIRELESSCONTROLLER "rt/wirelesscontroller"

int main()
{
    unitree::common::DdsEasyModel dm;

    /*
     * Init with defalue domain 0.
     * you can specified a cyclone dds config file in xml format by env name CYCLONEDDS_URI
     * just like
     * export CYCLONEDDS_URI=/unitree/etc/cyclonedds.xml
     * in current shell or set to .bashrc/.bash_file
     */
    dm.Init(0);

    /*
     * set topic to write
     */
    dm.SetTopic<unitree_go::msg::dds_::WirelessController_>(TOPIC_WIRELESSCONTROLLER);

    int32_t i=0;

    while (true)
    {
        unitree_go::msg::dds_::WirelessController_ msg;
        msg.rx() = 0.2;

        /*
         * write message
         */
        dm.WriteMessage<unitree_go::msg::dds_::WirelessController_>(TOPIC_WIRELESSCONTROLLER, msg);

        // std::cout << "Write Message: [" << msg.userID() << ", " << msg.message() << "]" << std::endl;

        sleep(1);
    }

    return 0;
}
