#ifndef CSVHANDLER_H
#define CSVHANDLER_H

#include <Arduino.h>

struct Quote {
    String author;
    String text;
};

Quote parseCSVLine(String line);
Quote readQuote(int targetLine);

#endif