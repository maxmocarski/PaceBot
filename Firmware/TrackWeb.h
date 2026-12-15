#pragma once
#include <esp_random.h>
#include <WiFi.h>
#include <WebServer.h>
#include "Page.h"
#include "Lap.h"
struct Request { char op; int lap; unsigned id; uint32_t at; };
struct Status { char data[960]; };
QueueHandle_t commands, reports;
WebServer web(80);
char password[17];
bool startWeb(Preferences &prefs,bool storage){
  commands=xQueueCreate(8,sizeof(Request));
  reports=xQueueCreate(1,sizeof(Status));
  if(!commands || !reports)return false;
  if(!storage || prefs.getBytesLength("wifi")!=16 || prefs.getBytes("wifi",password,16)!=16){
    snprintf(password,sizeof password,"%08x%08x",unsigned(esp_random()),unsigned(esp_random()));
    if(storage)prefs.putBytes("wifi",password,16);
  }
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAP("PaceBot",password,1,false,1))return false;
  Serial.printf("PaceBot Wi-Fi password %s  http://192.168.4.1/\n",password);
  const char *headers[]={"X-PaceBot"};
  web.collectHeaders(headers,1);
  web.on("/",HTTP_GET,[]{web.send_P(200,"text/html",page);});
  web.on("/state",HTTP_GET,[]{
    Status result{};
    web.sendHeader("Cache-Control","no-store");
    if(xQueuePeek(reports,&result,0))web.send(200,"application/json",result.data);
    else web.send(503);
  });
  web.on("/do",HTTP_POST,[]{
    if(web.hostHeader()!="192.168.4.1" || web.header("X-PaceBot")!="1"){web.send(403);return;}
    Request r{web.arg("op")[0],parseLap(web.arg("lap").c_str()),unsigned(web.arg("id").toInt()),millis()};
    if(r.op=='x'){xQueueReset(commands);xQueueSendToFront(commands,&r,0);}
    else if(!xQueueSend(commands,&r,0)){web.send(503);return;}
    web.send(202,"text/plain","queued");
  });
  web.begin();
  return xTaskCreatePinnedToCore([](void*){
    for(;;){web.handleClient(); vTaskDelay(2);}
  },"website",8192,nullptr,1,nullptr,0)==pdPASS;
}
