#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

class LedUdpBridge : public rclcpp::Node {
public:
    LedUdpBridge() : Node("led_udp_bridge")
    {
        declare_parameter<std::string>("esp_ip", "192.168.1.110");
        declare_parameter<int>("esp_port", 6000);

        esp_ip_ = get_parameter("esp_ip").as_string();
        esp_port_ = get_parameter("esp_port").as_int();

        sock_ = socket(AF_INET, SOCK_DGRAM, 0);

        memset(&addr_, 0, sizeof(addr_));
        addr_.sin_family = AF_INET;
        addr_.sin_port = htons(esp_port_);
        inet_pton(AF_INET, esp_ip_.c_str(), &addr_.sin_addr);

        sub_ = create_subscription<std_msgs::msg::Bool>(
            "led_cmd", 10,
            std::bind(&LedUdpBridge::callback, this, std::placeholders::_1)
        );

        RCLCPP_INFO(get_logger(), "UDP Bridge → %s:%d", esp_ip_.c_str(), esp_port_);
    }

private:
    void callback(const std_msgs::msg::Bool::SharedPtr msg)
    {
        const char *data = msg->data ? "LED:1" : "LED:0";
        sendto(sock_, data, strlen(data), 0, (sockaddr *)&addr_, sizeof(addr_));
    }

    int sock_;
    std::string esp_ip_;
    int esp_port_;
    sockaddr_in addr_;
    rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr sub_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<LedUdpBridge>());
    rclcpp::shutdown();
    return 0;
}
