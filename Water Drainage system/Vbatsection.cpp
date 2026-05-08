

#ifndef __INTELLISENSE__
// This code will be ignored by IntelliSense (VS Code)

byte pos = 0;

String Get_Response(String SearchIT, int response_length) // this is a function to get the response received
{
    s1 = String(GSM_rx_string); // assuming that received string is in the GSM_rx_string object (Phase 1)
    pos = s1.indexOf(SearchIT); // getting index of the string to be searched in the received string

    if (pos != -1) // -1 means searching string not found.
    {
        pos += SearchIT.length();                      // go to the end of the searching string
        s1 = s1.substring(pos, pos + response_length); // make a substring of what is recvd after the searchIT string
        s1.trim();
        // Serial.print("Resp =");
        // Serial.println(s1);
        // Serial.println("++++++++++++++++++++++++++++++++");
        return s1; // give the response
    }
    else
    {
        return String(""); // if pos == -1 then return empty string for now.
    }
}

void Get_Vbat(boolean SendByMQTT = false) // this gives the battery voltage
{
    ATcmd = "AT+CBC"; // this is the command to get the battery voltage
    Logit = false;    // variable used to decide whether to display or not
    Send_GSM_ATCMD(); // sends the command
    Logit = true;
    Vbat = Get_Response("+CBC: ", 7); // the reply is "+CBC: <vol>" so the length is of 6 chars now we
                                      // have to look at the 7th character

    // Serial.println(">>>> Vbat len =");
    // Serial.println(Vbat.length());
    if (SendByMQTT) // this is for MQTT protocol usage
    {
        payLoadSlave_add = 0;
        // Send_MQTT_Vbat();
    }
}

// caller below
void Start_MQTT()
{
    Logit = true;
    ATcmd = "ATE0"; // ATE0 turns off the echo mode, ATE1 turns on
    Send_GSM_ATCMD();
    ATcmd = "AT+CPMS=\"ME\",\"ME\",\"ME\""; // CPMS is Preffered Message storage and ME is local/internal storage
                                            // Another option is SM is for SIM storage
                                            // this sets the mem1, mem2 and mem3 to ME
                                            // mem1 is for reading and deleting messages
                                            // mem2 is for writing and sending new messages
                                            // mem3 is memory store for status reports
    Send_GSM_ATCMD();
    ATcmd = "AT+CMGF=1"; // selects the sms format 1-> text mode and 0 is PDU mode
    Send_GSM_ATCMD();
    ATcmd = "AT+CSCS=\"GSM\""; // sets the character set
    Send_GSM_ATCMD();
    ATcmd = "AT+CEREG?"; // returns the registration info (This is for 4G LTE)
    Send_GSM_ATCMD();
    ATcmd = "AT+CGATT?"; // Necessary that the value is 1 for packet switching
    Send_GSM_ATCMD();
    ATcmd = "AT+CGDCONT=1,\"IP\",\"www\"";
    Send_GSM_ATCMD();
    ATcmd = "AT+CGPADDR=1";
    Send_GSM_ATCMD();
    delay(1000);

    ATcmd = "AT+CMQTTSTART";
    Send_GSM_ATCMD();
    Get_MQTT_Start_Response();
    // process response
}

#else
// Your actual code goes here
// SomeWeirdMacroThatCausesRedSquiggles();
#endif