#ifndef NETWORK_H
#define NETWORK_H

// Initialize network services (start AP and webserver)
void network_init();

// Call regularly from main loop to process incoming web clients
void network_loop();

#endif // NETWORK_H
