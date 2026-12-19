#pragma once

#ifndef CONNECT_WLAN_H
#define CONNECT_WLAN_H

#include "sdkconfig.h"

#include <string>
#include <vector>

int wifi_init_sta(void);
std::string* getIPAddress();
#if CONFIG_LWIP_IPV6
std::vector<std::string> getIP6Addresses();
#endif /* CONFIG_LWIP_IPV6 */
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