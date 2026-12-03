#pragma once

#ifndef CONNECT_WLAN_H
#define CONNECT_WLAN_H

#include <string>
#include <vector>
#include "lwip/ip6_addr.h"
#include "esp_netif_ip_addr.h"

std::string IP6AddrToString(const ip6_addr_t & lwipAddr);
std::string IP6AddrToString(const esp_ip6_addr_t & espAddr);

int wifi_init_sta(void);
std::string* getIPAddress();
std::vector<std::string> getIP6Addresses();
std::string getIP6AddressesJson();
std::string* getSSID();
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