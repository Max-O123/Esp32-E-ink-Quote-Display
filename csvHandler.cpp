#include <stdlib.h>
#include <Arduino.h>
#include <LittleFS.h>
#include "csvHandler.h"

Quote parseCSVLine(String line) {

    Quote q;

    bool inQuotes = false;
    int splitIndex = -1;

    for (int i = 0; i < line.length(); i++) {

        char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;
        }

        if (c == ',' && !inQuotes) {
            splitIndex = i;
            break;
        }
    }

    if (splitIndex == -1) {
        q.author = "Unknown";
        q.text = line;
        return q;
    }

    q.author = line.substring(0, splitIndex);
    q.text = line.substring(splitIndex + 1);

    q.author.trim();
    q.text.trim();

    // remove surrounding quotes if present
    if (q.text.startsWith("\"") && q.text.endsWith("\"")) {
        q.text = q.text.substring(1, q.text.length() - 1);
    }
    Serial.print("Quote after parsing: ");
    Serial.println(q.text);
    Serial.print("Author after parsing: ");
    Serial.println(q.author);
    return q;
}

Quote readQuote(int targetLine) {

    File file = LittleFS.open("/data.csv", "r");

    if (!file) {
        Serial.println("FAILED TO OPEN CSV");
    }

    int line = 0;

    while (file.available()) {

        String current = file.readStringUntil('\n');
        current.replace("\r", "");
        Serial.printf("Line %d: %s\n", line, current.c_str());  // DEBUG


        if (line == targetLine) {
            Serial.println("MATCH FOUND");
            file.close();
            return parseCSVLine(current);
        }

        line++;
    }

    Serial.println("NO MATCH FOUND");
    
    file.close();

    Quote empty;
    empty.author = "";
    empty.text = "";

    return empty;
}