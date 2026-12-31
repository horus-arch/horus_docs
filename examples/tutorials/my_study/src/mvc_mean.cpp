/**
 * @file mvc_mean.cpp
 * @brief A calibration of EMG: the maximum of a muscle is its highest mean over a window, so one spike does not decide it.
 */

#include "horus_calibration_core/calibration.hpp"
#include "pluginlib/class_list_macros.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

namespace my_study
{

/** @brief Divides the envelope of a muscle by its highest mean over a window. */
class MvcMean : public horus_calibration_core::ScalarCalibration
{
public:
  /**
   * @brief Read the settings.
   * @param node  The node that hosts it.
   * @param name  Name of the calibration: its settings are the parameters `<name>.*`.
   */
  void configure(
    const rclcpp_lifecycle::LifecycleNode::SharedPtr & node, const std::string & name) override
  {
    const auto window = name + ".window";
    if (!node->has_parameter(window)) { /* it is called again for another subject */
      node->declare_parameter(window, 500);
    }
    window_ = node->get_parameter(window).as_int();
    if (window_ < 1) {
      throw std::invalid_argument("window must be at least 1 sample");
    }
  }

  /**
   * @brief Start to collect. The result in use stays.
   * @param unit  The muscle.
   */
  void begin(const std::string & unit) override { collected_[unit] = {}; }

  /**
   * @brief Take one sample of the envelope.
   * @param unit    The muscle.
   * @param sample  [V].
   */
  void add(const std::string & unit, const double & sample) override
  {
    auto & collected = collected_[unit];
    collected.window.push_back(sample);
    collected.sum += sample;
    if (static_cast<int>(collected.window.size()) > window_) {
      collected.sum -= collected.window.front();
      collected.window.pop_front();
    }
    if (static_cast<int>(collected.window.size()) == window_) {
      collected.highest = std::max(collected.highest, collected.sum / window_);
    }
  }

  /**
   * @brief Calculate the result. It is not used before load() gets it.
   * @param unit  The muscle.
   * @return The maximum, or why there is none.
   */
  horus_calibration_core::Result finish(const std::string & unit) override
  {
    horus_calibration_core::Result result;
    const double highest = collected_[unit].highest;
    if (!(highest > 0.0)) {
      result.summary = "it collected less than one window, or no signal";
      return result;
    }
    std::ostringstream text;
    text << std::fixed << std::setprecision(3) << highest * 1e3 << " mV, the highest mean";
    result.ok = true;
    result.data["maximum"] = highest; /* this is what the file of the subject gets */
    result.summary = text.str();
    return result;
  }

  /**
   * @brief Use a result from now on, a new one or one from a file.
   * @param unit  The muscle.
   * @param data  As finish() made it.
   * @return False when it is not a result of this calibration.
   */
  bool load(const std::string & unit, const YAML::Node & data) override
  {
    const auto maximum = data["maximum"].as<double>(NAN);
    if (!(maximum > 0.0)) {
      return false;
    }
    maximum_[unit] = maximum;
    return true;
  }

  /**
   * @brief Turn one sample into an activation.
   * @param unit    The muscle.
   * @param sample  [V] before, and 1 at the maximum after.
   * @return False when the muscle has no result.
   */
  bool apply(const std::string & unit, double & sample) const override
  {
    const auto maximum = maximum_.find(unit);
    if (maximum == maximum_.end()) {
      return false;
    }
    sample /= maximum->second;
    return true;
  }

private:
  /** @brief What is known while it collects. */
  struct Collected
  {
    std::deque<double> window; /**< the last samples [V] */
    double sum{0.0};           /**< of them [V] */
    double highest{0.0};       /**< mean of a window until now [V] */
  };

  int window_{1};                              /**< its length [samples] */
  std::map<std::string, Collected> collected_; /**< by muscle */
  std::map<std::string, double> maximum_;      /**< in use, by muscle [V] */
};

}  // namespace my_study

PLUGINLIB_EXPORT_CLASS(my_study::MvcMean, horus_calibration_core::ScalarCalibration)
