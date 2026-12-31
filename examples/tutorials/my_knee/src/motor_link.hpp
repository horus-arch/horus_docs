/**
 * @file motor_link.hpp
 * @brief The link to the motor of the knee: one short message to it, and one back.
 *
 * This one is UDP. A motor on CAN or on a serial port needs the same three functions, and the driver stays as it is.
 */

#ifndef MOTOR_LINK_HPP_
#define MOTOR_LINK_HPP_

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <array>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string>

namespace my_knee
{

/** @brief What the computer asks of the motor. */
enum class Ask : std::uint8_t {
  OFF = 0,  /**< no torque. The motor still answers with what it measures */
  MOVE = 1, /**< go to the target */
  CLEAR = 2 /**< forget the fault, and stay off */
};

/** @brief What the motor answers, in its own units and with its own signs. */
struct Answer
{
  bool fault{false};  /**< it switched itself off, for example because it is too hot */
  float angle{0.0F};  /**< of its encoder [deg] */
  float speed{0.0F};  /**< [deg/s] */
  float torque{0.0F}; /**< [Nm] */
  float strap{0.0F};  /**< raw value of the load cell in the strap [N] */
};

/** @brief A link that never waits, because the control loop calls it. */
class MotorLink
{
public:
  ~MotorLink() { close(); }

  /**
   * @brief Open the link.
   * @param address  Of the motor, such as 127.0.0.1.
   * @param port     Of the motor.
   * @return False when it cannot be opened.
   */
  bool open(const std::string & address, int port)
  {
    close();
    sockaddr_in motor{};
    motor.sin_family = AF_INET;
    motor.sin_port = htons(static_cast<std::uint16_t>(port));
    socket_ = ::socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK, 0);
    return socket_ >= 0 && inet_pton(AF_INET, address.c_str(), &motor.sin_addr) == 1 &&
           ::connect(socket_, reinterpret_cast<const sockaddr *>(&motor), sizeof(motor)) == 0;
  }

  /** @brief Close the link. */
  void close()
  {
    if (socket_ >= 0) {
      ::close(socket_);
      socket_ = -1;
    }
  }

  /**
   * @brief Send one message. The motor answers each one.
   * @param ask     What the motor has to do.
   * @param target  Where to go [deg of its encoder].
   */
  void send(Ask ask, float target)
  {
    std::array<char, 5> bytes{static_cast<char>(ask)};
    std::memcpy(&bytes[1], &target, sizeof(target));
    (void)::send(
      socket_, bytes.data(), bytes.size(), 0); /* a lost message is seen by the missing answer */
  }

  /**
   * @brief The newest answer that arrived, if any.
   * @return Nothing when none arrived since the last call.
   */
  std::optional<Answer> receive()
  {
    std::optional<Answer> newest;
    std::array<char, 17> bytes{};
    while (::recv(socket_, bytes.data(), bytes.size(), 0) == static_cast<ssize_t>(bytes.size())) {
      std::array<float, 4> values{};
      std::memcpy(values.data(), &bytes[1], sizeof(values));
      newest = Answer{bytes[0] != 0, values[0], values[1], values[2], values[3]};
    }
    return newest;
  }

private:
  int socket_{-1}; /**< -1: closed */
};

}  // namespace my_knee

#endif  // MOTOR_LINK_HPP_
