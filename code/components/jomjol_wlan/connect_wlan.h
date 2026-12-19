#pragma once

#ifndef CONNECT_WLAN_H
#define CONNECT_WLAN_H

#include "sdkconfig.h"

#include <string>
#include <vector>

int wifi_init_sta(void);
#if CONFIG_LWIP_IPV4
const std::string & getIP4Address();
#endif /* CONFIG_LWIP_IPV4 */
#ifdef CONFIG_LWIP_IPV6
std::vector<std::string> getIP6Addresses();
#endif /* CONFIG_LWIP_IPV6 */
std::string getPrimaryIPAddress(bool square_brackets = false);
std::vector<std::string> getIPAddresses();
std::vector<std::string> getDNSServers();
const std::string & getSSID();
std::string getBSSID();
int get_WIFI_RSSI();
std::string* getHostname();

bool getWIFIisConnected();
void WIFIDestroy();

#if (defined WLAN_USE_MESH_ROAMING && defined WLAN_USE_MESH_ROAMING_ACTIVATE_CLIENT_TRIGGERED_QUERIES)
void wifiRoamingQuery(void);
#endif

#ifdef WLAN_USE_ROAMING_BY_SCANNING
void wifiRoamByScanning(void);
#endif

#endif //CONNECT_WLAN_H