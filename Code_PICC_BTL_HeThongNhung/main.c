#include <16F877A.h>
#device ADC=10
#fuses HS, NOWDT, NOPROTECT, NOLVP
#use delay(clock=20000000)

// LCD 4-bit
#define LCD_RS_PIN      PIN_D1
#define LCD_RW_PIN      PIN_D2
#define LCD_ENABLE_PIN  PIN_D3
#define LCD_DATA4       PIN_D4
#define LCD_DATA5       PIN_D5
#define LCD_DATA6       PIN_D6
#define LCD_DATA7       PIN_D7
#include <lcd.c>

#define CAM_BIEN_DAD   PIN_C0  
#define NUT_CHON_MODE  PIN_B0  

// LED
#define LED_DO     PIN_B1  
#define LED_XANH   PIN_B2  
#define LED_VANG   PIN_B3  

void CaiADC(void) {
   setup_adc_ports(AN0);
   setup_adc(ADC_CLOCK_INTERNAL);
   set_adc_channel(0);
   delay_us(20);
}

void TatHetLED() {
   output_low(LED_DO);
   output_low(LED_XANH);
   output_low(LED_VANG);
}

void main() {
   unsigned int16 ADC_Value, DoAmDat;
   unsigned int32 Temp;
   int mode = 0;        // 0: Digital, 1: Analog
   int nut_truoc = 1;   // Trang thai truoc cua nut

   lcd_init();
   lcd_putc('\f');
   lcd_gotoxy(1,1);
   printf(lcd_putc," CAM BIEN DO AM ");
   delay_ms(2000); 

   CaiADC();

   TatHetLED(); 

   while(TRUE) {
   
      if(input(NUT_CHON_MODE) == 0 && nut_truoc == 1) {
         delay_ms(20); // chong doi
         if(input(NUT_CHON_MODE) == 0) {
            mode = !mode;  
            lcd_putc('\f'); 
         }
      }
      nut_truoc = input(NUT_CHON_MODE);

      // Ðoc gia tri Analog
      ADC_Value = read_adc();
      Temp = ((unsigned int32)ADC_Value * 100) / 1023;
      DoAmDat = (unsigned int16)Temp;
      

      if(mode == 0) {
         //DIGITAL
         lcd_gotoxy(1,1);
         printf(lcd_putc,"DIGITAL         ");
         
         lcd_gotoxy(1,2);
         if(input(CAM_BIEN_DAD) == 0) {
            printf(lcd_putc,"DAT ON DINH    ");
            output_high(LED_XANH);
            output_low(LED_DO);
            output_low(LED_VANG);
         } else {
            printf(lcd_putc,"DAT THIEU NUOC ");
            output_high(LED_DO);
            output_low(LED_XANH);
            output_low(LED_VANG);
         }
      }
      else {
         //ANALOG 
         lcd_gotoxy(1,1);
         printf(lcd_putc,"DO AM: %3lu%%   ", DoAmDat);

         lcd_gotoxy(1,2);
         if(DoAmDat < 50) {
            printf(lcd_putc,"DAT KHO        ");
            output_high(LED_DO);
            output_low(LED_XANH);
            output_low(LED_VANG);
         }
         else if(DoAmDat <= 75) {
            printf(lcd_putc,"DAT ON DINH    ");
            output_high(LED_XANH);
            output_low(LED_DO);
            output_low(LED_VANG);
         }
         else {
            printf(lcd_putc,"DAT UNG NUOC   ");
            output_high(LED_VANG);
            output_low(LED_DO);
            output_low(LED_XANH);
         }
      }

      delay_ms(200);
   }
}

