/*
 * This program is free software: you can redistribute it and/or modify it 
 * under the terms of the GNU General Public License as published by the 
 * Free Software Foundation, either version 3 of the License, or (at your 
 * option) any later version.
 * 
 * This program is distributed in the hope that it will be useful, but 
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY 
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for 
 * more details.
 * 
 * You should have received a copy of the GNU General Public License along 
 * with this program. If not, see <https://www.gnu.org/licenses/>.
 */

/*
    Author: Andrew Somerville <andy16666@gmail.com> 
    GitHub: andy16666
 */


#pragma once
#include <sys/_intsup.h>
#include <cstdlib>
#include <map>
#include <string>

#include <Arduino.h> 
#include <ArduinoJson.h>
#include <HTTPClient.h>

#include "util.h"
#include "Ping.h"

namespace AOS {

  class AOSHttpDevice
  {
    private: 
      PingStats pingStats;
	    long expiryTimeMs; 

    public: 
	    unsigned long updateTimeMs; 
      String hostname;
      bool set;
      
      AOSHttpDevice(String hostname, long expiryTimeMs) : pingStats()
      {
        this->updateTimeMs = 0; 
		    this->expiryTimeMs = expiryTimeMs; 
        this->hostname = hostname; 
        this->set = false; 
      }

      virtual void parse() = 0;
	    virtual bool execute(String params) = 0; 
      virtual void addTo(const char* key, JsonDocument& document) = 0; 
	    virtual bool execute()
      {
        return execute(String(""));
      };

      void setSet(bool set) { this->set = set; }; 
      bool isSet() { return set; };

      bool isExpired() { return !isSet() || updateTimeMs < millis() - expiryTimeMs; };

      bool pingTest() 
      {
        Ping ping = Ping::pingHost((this->hostname + ".local").c_str());
        pingStats.update(ping); 
        return ping.isSuccessful(); 
      };

      bool isOffline() 
      {
        // 5 seconds per timeout. 
        return pingStats.getConsecutiveFailed() > 2;
      };
  }; 

  template <typename ResponseType, typename DeviceType>
  class AOSHttpResponse
  {
    private: 
      int code; 
      String payload; 

    protected:
      unsigned long time; 
      String url; 

    public: 
      AOSHttpResponse(String url, int code, unsigned long time) 
      {
        this->code = code; 
        payload = String(""); 
        this->url = String(url); 
        this->time = time; 
      }; 

      void parse(DeviceType* dataObject)
      {	
        JsonDocument parsedOutput; 
        deserializeJson(parsedOutput, getPayload().c_str());

        parse(parsedOutput, dataObject); 
      };

      virtual void parse(JsonDocument parsedOutput, DeviceType* dataObject) = 0;

      unsigned long getTime() { return time; }; 

      bool hasPayload()
      {
        return payload.length() > 0; 
      };

      void setPayload(String payload) 
      {
        payload.replace("\n", "\r\n");
        this->payload = String(payload); 
      }; 

      String getPayload() { return payload; }; 
      void setTime(unsigned long time) { this->time = time; }; 
      void setCode(int code) { this->code = code; }
      int getCode() { return code; }; 
      bool isOK() { return code == HTTP_CODE_OK; }
      bool isInternalServerError() { return code == HTTP_CODE_INTERNAL_SERVER_ERROR; }

	    void print()
      {
        if (hasPayload())
        {
          Serial.printf("\r[%d]%s: %d: %s\r\n", time, url.c_str(), getCode(), getPayload().c_str());
        }
        else 
        {
          Serial.printf("\r[%d]%s: %d\r\n", time, url.c_str(), getCode());
        }
      }
  }; 
}
