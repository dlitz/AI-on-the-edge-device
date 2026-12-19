#include "ipaddr_helper.h"

#include "ClassLogFile.h"

#include <algorithm>

static const char *TAG = "ipaddr_helper";

#if LWIP_IPV4
std::string IPAddrToString(const ip4_addr_t & lwipAddr) {
    char buf[32];
    char *c_str = ip4addr_ntoa_r(&lwipAddr, buf, sizeof(buf));
    if (c_str == nullptr) {
        LogFile.WriteToFile(ESP_LOG_ERROR, TAG, "ip4addr_ntoa_r returned nullptr!");
        return std::string("");
    }
    return std::string(c_str);
}


std::string IPAddrToString(const esp_ip4_addr_t & espAddr) {
    char buf[16];
    char *c_str = esp_ip4addr_ntoa(&espAddr, buf, sizeof(buf));
    if (c_str == nullptr) {
        LogFile.WriteToFile(ESP_LOG_ERROR, TAG, "esp_ip4addr_ntoa returned nullptr!");
        return std::string("");
    }
    return std::string(c_str);
}
#endif /* LWIP_IPV4 */


#if LWIP_IPV6
std::string IPAddrToString(const ip6_addr_t & lwipAddr) {
    char buf[64];
    char *c_str = ip6addr_ntoa_r(&lwipAddr, buf, sizeof(buf));
    if (c_str == nullptr) {
        LogFile.WriteToFile(ESP_LOG_ERROR, TAG, "ip6addr_ntoa_r returned nullptr!");
        return std::string("");
    }
    std::string s(c_str);

    // Convert IPv6 address to lowercase, which is recommended by RFC 5952
    // but ignored by LWIP for some reason.
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });

    return s;
}


std::string IPAddrToString(const esp_ip6_addr_t & espAddr) {
    ip6_addr_t lwipAddr;
    ip6_addr_copy(lwipAddr, espAddr);
    return IPAddrToString(lwipAddr);
}
#endif /* LWIP_IPV6 */


#if LWIP_IPV4 && LWIP_IPV6
// ip_addr_t is aliased to ip4_addr_t or ip6_addr_t unless both IPV4 and IPV6 are configured
std::string IPAddrToString(const ip_addr_t & lwipAddr) {
    switch (IP_GET_TYPE(&lwipAddr)) {
        case IPADDR_TYPE_V4:
            return IPAddrToString(*ip_2_ip4(&lwipAddr));
        case IPADDR_TYPE_V6:
            return IPAddrToString(*ip_2_ip6(&lwipAddr));
        default:
            LogFile.WriteToFile(ESP_LOG_ERROR, TAG, "IPAddrToString(ip_addr_t) got unsupported address type " + std::to_string(IP_GET_TYPE(&lwipAddr)));
    }
    return std::string("");
}
#endif /* LWIP_IPV4 && LWIP_IPV6 */


std::string IPAddrToString(const esp_ip_addr_t & espAddr) {

    switch (espAddr.type) {
#if LWIP_IPV4
        case ESP_IPADDR_TYPE_V4:
            return IPAddrToString(espAddr.u_addr.ip4);
#endif /* LWIP_IPV4 */
#if LWIP_IPV6
        case ESP_IPADDR_TYPE_V6:
            return IPAddrToString(espAddr.u_addr.ip6);
#endif /* LWIP_IPV6 */
        default:
            LogFile.WriteToFile(ESP_LOG_ERROR, TAG, "IPAddrToString(esp_ip_addr_t) got unsupported address type " + std::to_string(espAddr.type));
    }
    return std::string("");
}


#if LWIP_IPV4
esp_err_t StringToIPAddr(const char *c_str, esp_ip4_addr_t & ip4) {
    return esp_netif_str_to_ip4(c_str, &ip4);
}
esp_err_t StringToIPAddr(const std::string & str, esp_ip4_addr_t & ip4) {
    return StringToIPAddr(str.c_str(), ip4);
}
#endif /* LWIP_IPV4 */

#if LWIP_IPV6
esp_err_t StringToIPAddr(const char *c_str, esp_ip6_addr_t & ip6) {
    return esp_netif_str_to_ip6(c_str, &ip6);
}
esp_err_t StringToIPAddr(const std::string & str, esp_ip6_addr_t & ip6) {
    return StringToIPAddr(str.c_str(), ip6);
}
#endif /* LWIP_IPV6 */

esp_err_t StringToIPAddr(const char *c_str, esp_ip_addr_t & ipaddr) {
    esp_err_t err = ESP_FAIL;

#if LWIP_IPV4
    esp_ip4_addr_t ip4;
    err = StringToIPAddr(c_str, ip4);
    if (err == ESP_OK) {
        memset(&ipaddr, 0, sizeof(ipaddr));
        ipaddr.u_addr.ip4 = ip4;
        ipaddr.type = ESP_IPADDR_TYPE_V4;
        return ESP_OK;
    }
#endif /* LWIP_IPV4 */

#if LWIP_IPV6
    esp_ip6_addr_t ip6;
    err = StringToIPAddr(c_str, ip6);
    if (err == ESP_OK) {
        memset(&ipaddr, 0, sizeof(ipaddr));
        ipaddr.u_addr.ip6 = ip6;
        ipaddr.type = ESP_IPADDR_TYPE_V6;
        return ESP_OK;
    }
#endif /* LWIP_IPV6 */

    return err;
}

esp_err_t StringToIPAddr(const std::string & str, esp_ip_addr_t & addr) {
    return StringToIPAddr(str.c_str(), addr);
}
