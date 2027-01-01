/*
 Project Name - CAR BLACK BOX
  Student Name - AMMAVARI CHAKRESH
  Date         - 31/03/2026
  Description  -  
                 This project is about building a vehicle monitoring system, similar to a black box used in cars. 
                 It keeps track of important details like time, speed, and gear position while the vehicle is running.
                 The system continuously shows the current data on an LCD screen, so the user can see everything in real time. 
                 Whenever there is a change in gear or a special event like a collision, 
                 the system automatically saves that information along with the exact time. 
                 This helps in keeping a record of what happened and when it happened.

                 To make this work, I used a Real-Time Clock (RTC) to maintain accurate time and an ADC to measure speed.
                 The gear is controlled using a keypad, which makes it easy to simulate different driving conditions.

                All the recorded data is stored in an external memory (EEPROM), and the user can later:

                View the saved logs on CLCD
                Clear the logs
                Set the time of RTC
                Download the logs to a computer using UART

                This system acts like a mini black box for a vehicle, helping to record and review important events,
                 which can be useful for analysis and monitoring.
 
                 */