#ifndef WEB_DASHBOARD_H
#define WEB_DASHBOARD_H

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>
#include "cycle_engine.h"
#include "valve_controller.h"
#include "config.h"

class WebDashboard {
public:
    WebDashboard();

    void begin();
    void update(); // Call in loop()

    String getIPAddress() const;

private:
    WebServer _server;

    void setupRoutes();
    void handleRoot();
    void handleGetStatus();
    void handleStartCycle();
    void handlePauseCycle();
    void handleResumeCycle();
    void handleStopCycle();
    void handleConfigCycle();
    void handleManualValve();

    void sendJsonResponse(int code, const String& json);
};

extern WebDashboard dashboard;

#endif // WEB_DASHBOARD_H
