

#ifndef __INTELLISENSE__
// This code will be ignored by IntelliSense (VS Code)
int SIM_Removed = 0;
String ATcmd;
boolean Logit = true;
String s1;

byte Send_GSM_ATCMD_part(void) // Or use return type as char * ATcmd
{

    // uses globat variable ATcmd
    byte flag = 0;
    int i = 0;
    int j = 0;
    int try_count = 0;
    do
    {
        mySoftSerial.flush();
        for (i = 0; i < 100; i++)
            GSM_rx_string[i] = 0x0;
        i = 0;

        if (Logit)
        {
            Serial.print("\n Try: ");
            Serial.println(try_count);
            Serial.print("Length: ");
            Serial.println(String(ATcmd).length());
            Serial.print("Len_At: ");
            Serial.println((ATcmd).indexOf("AT+CMQT"));
            Serial.print("Command sent:-->> ");
            Serial.println(ATcmd);
        }
        // SMT OLD comment

        if (ATcmd.indexOf("AT+CMQT") > -1)
        {
            int jjm = String(ATcmd).length();
            Serial.println("ATl =" + String(jjm));
            if (jjm > 10)
            {
                int jj = 0;
                while (jj < jjm)
                {
                    mySoftSerial.write(ATcmd[jj++]);
                    Serial.print(".");
                }
            };
            // mySoftSerial.println();
            delay(300);
        }
        else
            mySoftSerial.print(ATcmd); // old style OLD??
        try_count++;
        // delay(200);

        return 0;

        while (mySoftSerial.available() == 0)
            ;                                // Wait for GSM Modem to respond
        while (mySoftSerial.available() > 0) // Read Received Response from GSM Module
        {
            GSM_rx_string[i] = mySoftSerial.read();
            if (Logit)
                Serial.print(GSM_rx_string[i]);
            // if(toupper(GSM_rx_string[j])=='O'&&toupper(GSM_rx_string[j+1])=='K')
            if ((i > 0) && (toupper(GSM_rx_string[i - 1]) == 'O') && (toupper(GSM_rx_string[i]) == 'K'))
            {
                flag = 1;
                Serial.println("\nOK Received");

                if (try_count > 25)
                {
                    Serial.println(Message[MDM_NO_RESP]);
                    while (1)
                        ;
                }
                if (i == 95)
                    break;
            }
            // delay(100);
            i++;
        }
    } while (flag == 0);

    if (flag == 1)
    {
        SIM_Removed = 0;
        s1 = String(GSM_rx_string);
        SIM_Removed = s1.indexOf("SIM REMOVED");
        if (SIM_Removed != -1)
        {
            Serial.println(Message[MDM_NO_SIM]);
            Serial.println(SIM_Removed);
            Serial.println("\n");
            SIM_Removed = 1;
            while (1)
                ;
            return 0;
        }
        else
        {
            return 1;
        }
    }
    else
        return 0;
}

#else
// Your actual code goes here
// SomeWeirdMacroThatCausesRedSquiggles();
#endif
