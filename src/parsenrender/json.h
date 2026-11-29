#pragma once
#include <drogon/HttpTypes.h>
#include <json/value.h>

#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

#include "poll.h"
#include "sse.h"
#include "widget.h"
#include "window.h"

namespace ParseJson {

using containerType = std::variant<std::atomic<int>, std::atomic<float>, std::string>;
class HttpWindowWrapper {
protected:
    std::unordered_map<std::string, containerType> buffer_container;
    std::unordered_map<std::string, std::mutex> network_buffer_mtx;
    std::unordered_map<std::string, std::function<void(const Json::Value&)>> widget_updates_fr;
    std::unordered_map<std::string, std::vector<double>> map_vector_double;
    std::unordered_map<std::string, std::vector<std::string>> map_vector_string;
    std::unordered_map<std::string, std::variant<std::vector<Widgets::Table::tableRowContainer>,
                                                 std::vector<double>, std::vector<std::string>>>
        vector_buffer_container;
    std::array<char, 250> host{}, host_endpoint{};
    std::array<char, 512> auth_buf{};
    uint64_t port = 443;  // keep https as default
    bool use_sse = true;
    bool in_init_phase;

public:
    static uint32_t window_count;
    uint32_t win_idx;
    std::string win_label;
    std::string auth_token;
    HttpWindowWrapper();
    HttpWindowWrapper(const HttpWindowWrapper&) = delete;
    // HttpWindowWrapper(HttpWindowWrapper&&) = default;
    HttpWindowWrapper(const std::string_view label, const std::string_view host,
                      const std::string_view endpoint, const int port,
                      const std::string_view connection_type);

    HttpWindowWrapper(const std::string_view label, const std::string_view host,
                      const std::string_view endpoint, const int port,
                      const std::string_view connection_type, const std::string_view auth_token);
    std::variant<std::monostate, HttpPoll::Poll, Sse::SSE> connection;
    std::optional<Window::Window> window;

    void addText(const std::string& _label, std::string_view data);
    // void addRadialGauge(const std::string& _label, int data, int min, int max);
    void addRadialGauge(const std::string& _label, float data, float min, float max);
    void addPlot(const std::string& _label, float data,
                 Widgets::Plot<float>::type ptype = Widgets::Plot<float>::type::Line);

    void addBarPlot(const std::string& _label, std::vector<double>&& data,
                    std::vector<std::string>&& format_labels);
    void addButton(const std::string& _label, const std::string& endpoint,
                   drogon::HttpMethod method);

    void addImage(const std::string& _label, const std::string& endpoint);
    void addTable(const std::string& _label, std::vector<std::string>&& header,
                  std::vector<Widgets::Table::tableRowContainer>&& rows = {});

    void renderHeader();
    void parseJSON();
    void initFRs();
};
}  // namespace ParseJson
