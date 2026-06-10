#ifndef YATILIA_HPP
#define YATILIA_HPP
#include "config.hpp"
#include "Commands.hpp"
#include <inttypes.h>

class LCD_Information {
    public:
        uint8_t manufacturer_id;
        uint8_t driver_version_id;
        uint8_t driver_id;
};

class LCD_Status {
    public:
        bool booster_voltage;
        bool row_address_order;
        bool column_address_order;
        bool row_column_exchange;
        bool vertical_refresh_order;
        bool horizontal_refresh_order;
        bool rgb_order;
        uint8_t interface_color_pixel_format;
        bool idle_mode;
        bool partial_mode;
        bool sleep_mode;
        bool display_mode;
        bool vertical_scroll_status;
        bool display_status;
        bool tearing_effect_status;
        bool tearing_effect_line_mode;
        bool gamma_curve_selection;
    };   

    class LCD_Power_Mode {
        public:
            // 0 could be booster off or fault
            bool booster_status;
            bool idle_status;
            bool partial_mode_status;
            bool sleep_mode_status;
            bool display_normal_mode_status;
            bool display_status;
    };

class LCD_Controller {
    private:
        void init(){
          pinMode(LCD_CS, OUTPUT);
          pinMode(LCD_WR, OUTPUT);
          pinMode(LCD_RST, OUTPUT);
          pinMode(LCD_RS, OUTPUT);
          pinMode(LCD_RD, OUTPUT);

          set_data_port_out();
        }

        void set_data_port_out(){
          pinMode(LCD_D0, OUTPUT);
          pinMode(LCD_D1, OUTPUT);
          pinMode(LCD_D2, OUTPUT);
          pinMode(LCD_D3, OUTPUT);
          pinMode(LCD_D4, OUTPUT);
          pinMode(LCD_D5, OUTPUT);
          pinMode(LCD_D6, OUTPUT);
          pinMode(LCD_D7, OUTPUT);
        }

        void set_data_port_in(){
          pinMode(LCD_D0, INPUT);
          pinMode(LCD_D1, INPUT);
          pinMode(LCD_D2, INPUT);
          pinMode(LCD_D3, INPUT);
          pinMode(LCD_D4, INPUT);
          pinMode(LCD_D5, INPUT);
          pinMode(LCD_D6, INPUT);
          pinMode(LCD_D7, INPUT);
        }

        void set_chip_select(uint8_t state){
          if(state == 0){
            digitalWrite(LCD_CS, LOW);
          }else {
            digitalWrite(LCD_CS, HIGH);
          }
        }

        void set_write(uint8_t state){
            if(state == 0){
            digitalWrite(LCD_WR, LOW);
          }else {
            digitalWrite(LCD_WR, HIGH);
          }
        }
        
        void set_read(uint8_t state){
            if(state == 0){
            digitalWrite(LCD_RD, LOW);
          }else {
            digitalWrite(LCD_RD, HIGH);
          }
        }

        void set_rs(uint8_t state){
            if(state == 0){
            digitalWrite(LCD_RS, LOW);
          }else {
            digitalWrite(LCD_RS, HIGH);
          }
        }
        
        uint8_t read_byte(){
          uint8_t data = 0;

          data &= (digitalRead(LCD_D0) << 0);
          data &= (digitalRead(LCD_D1) << 1);
          data &= (digitalRead(LCD_D2) << 2);
          data &= (digitalRead(LCD_D3) << 3);
          data &= (digitalRead(LCD_D4) << 4);
          data &= (digitalRead(LCD_D5) << 5);
          data &= (digitalRead(LCD_D6) << 6);
          data &= (digitalRead(LCD_D7) << 7);

          return data;
        }

        void set_byte(uint8_t data){
          set_data_port_out();
          digitalWrite(LCD_D0, (1 << 0) & data);
          digitalWrite(LCD_D1, (1 << 1) & data);
          digitalWrite(LCD_D2, (1 << 2) & data);
          digitalWrite(LCD_D3, (1 << 3) & data);
          digitalWrite(LCD_D4, (1 << 4) & data);
          digitalWrite(LCD_D5, (1 << 5) & data);
          digitalWrite(LCD_D6, (1 << 6) & data);
          digitalWrite(LCD_D7, (1 << 7) & data);
        }
 
        uint8_t send_read(){
            set_chip_select(0);
            set_write(1);
            set_rs(1);
            
            set_data_port_in();

            uint8_t data = 0;
            set_read(1);
            data = read_byte();
            set_data_port_out();
            set_read(0);

            return data;
        }

        void enter_cmd_mode(){
            set_chip_select(0);
            set_read(1);
            set_rs(0);
            set_write(0);
            set_data_port_out();
        }

        void enter_parameter_mode(){
          set_chip_select(0);
          set_read(1);
          set_rs(1);
        }

        void enter_read_mode(){
          set_chip_select(0);
          set_write(1);
          set_rs(1);
        }

        void send_cmd(){
            set_write(1);
        }

    public:
        LCD_Controller(){}
        void nop(){
            enter_cmd_mode();
            set_byte(NOP);
            send_cmd();
        }

        void software_reset(){
            enter_cmd_mode();
            set_byte(SOFTWARE_RESET);
            send_cmd();
        }

        void hardware_reset() {
          enter_cmd_mode();
          digitalWrite(LCD_RST, HIGH);
          digitalWrite(LCD_RST, LOW);
        }

        /*
         * data[0] = dummy data
         * data[1] = Manufacturer ID
         * data[2] = Driver Version ID
         * data[3] = Driver ID
        */
        LCD_Information read_display_ID(){
            enter_cmd_mode();
            set_byte(READ_DISP_ID);
            send_cmd();

            LCD_Information data;

            send_read(); // dummy read
            data.manufacturer_id = send_read();
            data.driver_version_id = send_read();
            data.driver_id = send_read();

            return data;
        }

        LCD_Status read_display_status(){
            enter_cmd_mode();
            set_byte(READ_DISP_STATUS);
            send_cmd();

            LCD_Status status;
            uint8_t buffer;
            // dummy read
            send_read();
            buffer = send_read();
            status.booster_voltage = buffer & (1 << 7);
            status.row_address_order = buffer & (1 << 6);
            status.column_address_order = buffer & (1 << 5);
            status.row_column_exchange = buffer & (1 << 4);
            status.vertical_refresh_order = buffer & (1 << 3);
            status.rgb_order = buffer & (1 << 2);
            status.horizontal_refresh_order = buffer & (1 << 1);
            
            buffer = send_read();
            status.interface_color_pixel_format = buffer >> 4;
            status.idle_mode = buffer & (1 << 3);
            status.partial_mode = buffer & (1 << 2);
            status.sleep_mode = buffer & (1 << 1);
            status.display_mode = buffer & (1 << 0);

            buffer = send_read();
            status.display_status = buffer & (1 << 2);
            status.tearing_effect_status = buffer & (1 << 1);
            status.gamma_curve_selection = buffer & (1 << 0);
            
            buffer = send_read();
            status.tearing_effect_line_mode = buffer & (1 << 5);
            
            return status;
        }

        LCD_Power_Mode read_display_power_mode(){
            enter_cmd_mode();
            set_byte(READ_DISP_POWER_MODE);
            send_cmd();

            LCD_Power_Mode power_mode;
            uint8_t buffer;
            // dummy read
            send_read();
            buffer = send_read();
            power_mode.booster_status = buffer & (1 << 7);
            power_mode.idle_status = buffer & (1 << 6);
            power_mode.partial_mode_status = buffer & (1 << 5);
            power_mode.sleep_mode_status = buffer & (1 << 4);
            power_mode.display_normal_mode_status = buffer & (1 << 3);
            power_mode.display_status = buffer & (1 << 2);

            return power_mode;
        }

        /* Wait 120ms before sending sleep out command */
        void enter_sleep_mode(){
            enter_cmd_mode();
            set_byte(ENTER_SLEEP_MODE);
            send_cmd();
        }

        void wake_up(){
            enter_cmd_mode();
            set_byte(SLEEP_OUT);
            send_cmd();
            // Since display is doing some internal initialization after sleep out command, we need to wait a bit before sending any other command
            unsigned long start_time = millis();
            while(millis() - start_time < 5);
        }

        void partial_mode_on(){
            enter_cmd_mode();
            set_byte(PARTIAL_MODE_ON);
            send_cmd();
        }

        void normal_display_mode_on(){
            enter_cmd_mode();
            set_byte(NORMAL_DISP_MODE_ON);
            send_cmd();
        }

        void invert_off(){
            enter_cmd_mode();
            set_byte(INVERT_OFF);
            send_cmd();
        }

        void invert_on(){
            enter_cmd_mode();
            set_byte(INVERT_ON);
            send_cmd();
        }

};

#endif
