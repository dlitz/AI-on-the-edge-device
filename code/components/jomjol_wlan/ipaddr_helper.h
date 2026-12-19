#pragma once

#include <string>

#include "esp_netif.h"
#include "esp_netif_ip_addr.h"
#include "lwip/ip_addr.h"

#if LWIP_IPV4
std::string IPAddrToString(const ip4_addr_t & lwipAddr);
std::string IPAddrToString(const esp_ip4_addr_t & espAddr);
#endif /* LWIP_IPV4 */

#if LWIP_IPV6
std::string IPAddrToString(const ip6_addr_t & lwipAddr);
std::string IPAddrToString(const esp_ip6_addr_t & espAddr);
#endif /* LWIP_IPV6 */

#if LWIP_IPV4 && LWIP_IPV6
std::string IPAddrToString(const ip_addr_t & lwipAddr);
#endif /* LWIP_IPV4 && LWIP_IPV6 */
std::string IPAddrToString(const esp_ip_addr_t & espAddr);

#if LWIP_IPV4
esp_err_t StringToIPAddr(const char *c_str, esp_ip4_addr_t & ip4);
esp_err_t StringToIPAddr(const std::string & str, esp_ip4_addr_t & ip4);
#endif /* LWIP_IPV4 */
#if LWIP_IPV6
esp_err_t StringToIPAddr(const char *c_str, esp_ip6_addr_t & ip6);
esp_err_t StringToIPAddr(const std::string & str, esp_ip6_addr_t & ip6);
#endif /* LWIP_IPV6 */
esp_err_t StringToIPAddr(const char *c_str, esp_ip_addr_t & ipaddr);
esp_err_t StringToIPAddr(const std::string & str, esp_ip_addr_t & addr);
