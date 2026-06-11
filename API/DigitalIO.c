#include "DigitalIO.h"

_LEDCtrlStru HVPSLEDCtrlRed;
_LEDCtrlStru HVPSLEDCtrlBlue;
_LEDCtrlStru HVPSLEDCtrlGreen;
_LEDCtrlStru CHILLEDCtrlRed;
_LEDCtrlStru CHILLEDCtrlBlue;
_LEDCtrlStru CHILLEDCtrlGreen;
_LEDCtrlStru HEADLEDCtrlRed;
_LEDCtrlStru HEADLEDCtrlBlue;
_LEDCtrlStru HEADLEDCtrlGreen;

//Tri led reading period counter millisecond
uint16_t TRILEDServicePeriodcount   =	0;
//Tri led reading period millisecond 
uint16_t TRILEDPeriod               =	100;

/********************************************************************//**
 * @brief       Service the Tri Color
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void TriLEDInit()
{
    // Set the LEDs for the common anode/ cathode
    FRONTLED_EN();
    
    HVPSLED_OFF();
    CHILLED_OFF();
    HEADLED_OFF();
    
    CurrentPWMConfig(PWMPRESCALE,PWMPeriod);
    
    HVPSREDLEDBRI(LEDON);    
   	HVPSLEDRedStart();
    
    HVPSGREENLEDBRI(LEDON);				
   	HVPSLEDGreenStart();
    
    HVPSBLUELEDBRI(LEDON);				
   	HVPSLEDBlueStart();
    
    CHILREDLEDBRI(LEDON);				
   	ChilLEDRedStart();
    
    CHILGREENLEDBRI(LEDON);				
   	ChilLEDGreenStart();
    
    CHILBLUELEDBRI(LEDON);			
   	ChilLEDBlueStart();
    
    HEADREDLEDBRI(LEDON);				
   	HeadLEDRedStart();
    
    HEADGREENLEDBRI(LEDON);				
   	HeadLEDGreenStart();
    
    HEADBLUELEDBRI(LEDON);			
   	HeadLEDBlueStart();
    
    CurrentPWMTimerStart();
}

/********************************************************************//**
 * @brief       Service the Tri Color (HVPS LED, CHILLER LED, HEAD LED)
 * @param[in]   None
 * @return      NONE
 *********************************************************************/
void TriLEDService()
{    
    // Check that red led state change is required
    if(HVPSLEDCtrlRed.Type)
    {
        // check led count reach to 0, to avoid the negative and wait for on time
        if(HVPSLEDCtrlRed.CtrlONTimeCnt)
        {                
            // count the on time
            HVPSLEDCtrlRed.CtrlONTimeCnt--;
            
            // check that on time over for state change
            if(HVPSLEDCtrlRed.CtrlONTimeCnt==0)
            {
                // off the led
                HVPSREDLEDBRI(LEDOFF);
                
                // check that off time not 0  and blink count also not over 
                if((HVPSLEDCtrlRed.Offtime)&&(HVPSLEDCtrlRed.CtrlBlinkCnt))
                {
                    // load the off time for blink
                    HVPSLEDCtrlRed.CtrlOFFTimeCnt=HVPSLEDCtrlRed.Offtime;  
                    //check that it is a continuous count
                    if(HVPSLEDCtrlRed.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HVPSLEDCtrlRed.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    // there after no change the state for off
                    HVPSLEDCtrlRed.Type=LEDNOChange;
                }   
            }
        }
        // check led count reach to 0, to avoid the negative and wait for off time
        else if(HVPSLEDCtrlRed.CtrlOFFTimeCnt)
        {
            // count the off time
            HVPSLEDCtrlRed.CtrlOFFTimeCnt--; 
            // check that on time over for state change
            if(HVPSLEDCtrlRed.CtrlONTimeCnt==0)
            {
                // on the led
                HVPSREDLEDBRI(LEDON);
                // check that on time not 0 and blink count also not over
                if((HVPSLEDCtrlRed.Ontime)&&(HVPSLEDCtrlRed.CtrlBlinkCnt))
                {
                    // load the on time for blink
                    HVPSLEDCtrlRed.CtrlONTimeCnt=HVPSLEDCtrlRed.Ontime;
                    // check that it continues the count
                    if(HVPSLEDCtrlRed.CtrlBlinkCnt!=255)
                    {
                        // count the blink
                        HVPSLEDCtrlRed.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    // there after no change in the state for on
                    HVPSLEDCtrlRed.Type=LEDNOChange;
                }                
            }
        }       
    }
    
    // Check that green led state change is required
    if(HVPSLEDCtrlGreen.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time
        if(HVPSLEDCtrlGreen.CtrlONTimeCnt)
        {                
            //count the on time
            HVPSLEDCtrlGreen.CtrlONTimeCnt--;
            //check that on time over for state change
            if(HVPSLEDCtrlGreen.CtrlONTimeCnt==0)
            {
                //off the led
                HVPSGREENLEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((HVPSLEDCtrlGreen.Offtime)&&(HVPSLEDCtrlGreen.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    HVPSLEDCtrlGreen.CtrlOFFTimeCnt=HVPSLEDCtrlGreen.Offtime;  
                    if(HVPSLEDCtrlGreen.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HVPSLEDCtrlGreen.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change in the state for off
                    HVPSLEDCtrlGreen.Type=LEDNOChange;
                }   
            }
        }
        
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(HVPSLEDCtrlGreen.CtrlOFFTimeCnt)
        {      
            //count the off time
            HVPSLEDCtrlGreen.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(HVPSLEDCtrlGreen.CtrlONTimeCnt==0)
            {
                //on the led
                HVPSGREENLEDBRI(LEDON);
                 //check that on time not 0 and blink count also not over
                if((HVPSLEDCtrlGreen.Ontime)&&(HVPSLEDCtrlGreen.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    HVPSLEDCtrlGreen.CtrlONTimeCnt=HVPSLEDCtrlGreen.Ontime;
                    //check that it is a continues count
                    if(HVPSLEDCtrlGreen.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HVPSLEDCtrlGreen.CtrlBlinkCnt--;
                    }
                }

                else
                {       
                    //there after no change in the state for on
                    HVPSLEDCtrlGreen.Type=LEDNOChange;
                }                
            }
        }       
    }
    
    //check that blue led state change required
    if(HVPSLEDCtrlBlue.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time
        if(HVPSLEDCtrlBlue.CtrlONTimeCnt)
        {
            //count the on time
            HVPSLEDCtrlBlue.CtrlONTimeCnt--;
            //check that on time over for state change
            if(HVPSLEDCtrlBlue.CtrlONTimeCnt==0)
            {
                //off the led
                HVPSBLUELEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((HVPSLEDCtrlBlue.Offtime)&&(HVPSLEDCtrlBlue.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    HVPSLEDCtrlBlue.CtrlOFFTimeCnt=HVPSLEDCtrlBlue.Offtime;  
                    //check that it is a continues count
                    if(HVPSLEDCtrlBlue.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HVPSLEDCtrlBlue.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change the state for off
                    HVPSLEDCtrlBlue.Type=LEDNOChange;
                }   
            }
        }
        
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(HVPSLEDCtrlBlue.CtrlOFFTimeCnt)
        {          
            //count the off time
            HVPSLEDCtrlBlue.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(HVPSLEDCtrlBlue.CtrlONTimeCnt==0)
            {
                //on the led
                HVPSBLUELEDBRI(LEDON);
                //check that on time not 0 and blink count also not over
                if((HVPSLEDCtrlBlue.Ontime)&&(HVPSLEDCtrlBlue.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    HVPSLEDCtrlBlue.CtrlONTimeCnt=HVPSLEDCtrlBlue.Ontime;
                    //check that it is a continues count
                    if(HVPSLEDCtrlBlue.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HVPSLEDCtrlBlue.CtrlBlinkCnt--;
                    }
                }

                else
                {   
                    //there after no change in the state for on
                    HVPSLEDCtrlBlue.Type=LEDNOChange;
                }                
            }
        }       
    }
    //check that red led state change required
    if(CHILLEDCtrlRed.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time 
        if(CHILLEDCtrlRed.CtrlONTimeCnt)
        {          
            //count the on time
            CHILLEDCtrlRed.CtrlONTimeCnt--;
            
            //check that on time over for state change
            if(CHILLEDCtrlRed.CtrlONTimeCnt==0)
            {
                 //off the led 
                CHILREDLEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((CHILLEDCtrlRed.Offtime)&&(CHILLEDCtrlRed.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    CHILLEDCtrlRed.CtrlOFFTimeCnt=CHILLEDCtrlRed.Offtime;  
                     //check that it is a continues count
                    if(CHILLEDCtrlRed.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        CHILLEDCtrlRed.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change the state for off
                    CHILLEDCtrlRed.Type=LEDNOChange;
                }   
            }
        }
        
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(CHILLEDCtrlRed.CtrlOFFTimeCnt)
        {             
             //count the off time   
            CHILLEDCtrlRed.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(CHILLEDCtrlRed.CtrlONTimeCnt==0)
            {
                //on the led
                CHILREDLEDBRI(LEDON);
                  //check that on time not 0 and blink count also not over
                if((CHILLEDCtrlRed.Ontime)&&(CHILLEDCtrlRed.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    CHILLEDCtrlRed.CtrlONTimeCnt=CHILLEDCtrlRed.Ontime;
                     //check that it is a continues count
                    if(CHILLEDCtrlRed.CtrlBlinkCnt!=255)
                    {
                         //count the blink
                        CHILLEDCtrlRed.CtrlBlinkCnt--;
                    }
                }

                else
                {       
                    //there after no change the state for on
                    CHILLEDCtrlRed.Type=LEDNOChange;
                }                
            }
        }       
    }
    
    //check that green led state change required
    if(CHILLEDCtrlGreen.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time
        if(CHILLEDCtrlGreen.CtrlONTimeCnt)
        {                
             //count the on time
            CHILLEDCtrlGreen.CtrlONTimeCnt--;
            
            //check that on time over for state change
            if(CHILLEDCtrlGreen.CtrlONTimeCnt==0)
            {
                 //off the led
                CHILGREENLEDBRI(LEDOFF);
                  //check that off time not 0 and blink count also not over
                if((CHILLEDCtrlGreen.Offtime)&&(CHILLEDCtrlGreen.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    CHILLEDCtrlGreen.CtrlOFFTimeCnt=CHILLEDCtrlGreen.Offtime;  
                    //check that it is a continues count
                    if(CHILLEDCtrlGreen.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        CHILLEDCtrlGreen.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change the state for off
                    CHILLEDCtrlGreen.Type=LEDNOChange;
                }   
            }
        }
        
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(CHILLEDCtrlGreen.CtrlOFFTimeCnt)
        {                
            //count the off time
            CHILLEDCtrlGreen.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(CHILLEDCtrlGreen.CtrlONTimeCnt==0)
            {
                //on the led
                CHILGREENLEDBRI(LEDON);
                //check that on time not 0 and blink count also not over
                if((CHILLEDCtrlGreen.Ontime)&&(CHILLEDCtrlGreen.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    CHILLEDCtrlGreen.CtrlONTimeCnt=CHILLEDCtrlGreen.Ontime;
                    //check that it is a continues count
                    if(CHILLEDCtrlGreen.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        CHILLEDCtrlGreen.CtrlBlinkCnt--;
                    }
                }

                else
                {         
                    //there after no change in the state for on
                    CHILLEDCtrlGreen.Type=LEDNOChange;
                }                
            }
        }       
    }
    
    //check that blue led state change required
    if(CHILLEDCtrlBlue.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time
        if(CHILLEDCtrlBlue.CtrlONTimeCnt)
        {                
            //count the on time
            CHILLEDCtrlBlue.CtrlONTimeCnt--;
            
            //check that on time over for state change
            if(CHILLEDCtrlBlue.CtrlONTimeCnt==0)
            {
                //off the led
                CHILBLUELEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((CHILLEDCtrlBlue.Offtime)&&(CHILLEDCtrlBlue.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    CHILLEDCtrlBlue.CtrlOFFTimeCnt=CHILLEDCtrlBlue.Offtime;  
                    //check that it is a continues count
                    if(CHILLEDCtrlBlue.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        CHILLEDCtrlBlue.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change the state for off
                    CHILLEDCtrlBlue.Type=LEDNOChange;
                }   
            }
        }
        
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(CHILLEDCtrlBlue.CtrlOFFTimeCnt)
        {                
            //count the off time
            CHILLEDCtrlBlue.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(CHILLEDCtrlBlue.CtrlONTimeCnt==0)
            {
                 //on the led
                CHILBLUELEDBRI(LEDON);
                //check that on time not 0 and blink count also not over
                if((CHILLEDCtrlBlue.Ontime)&&(CHILLEDCtrlBlue.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    CHILLEDCtrlBlue.CtrlONTimeCnt=CHILLEDCtrlBlue.Ontime;
                    //check that it is a continues count
                    if(CHILLEDCtrlBlue.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        CHILLEDCtrlBlue.CtrlBlinkCnt--;
                    }
                }

                else
                {         
                    //there after no change in the state for on
                    CHILLEDCtrlBlue.Type=LEDNOChange;
                }                
            }
        }       
    }
    
    //check that red led state change required
    if(HEADLEDCtrlRed.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time
        if(HEADLEDCtrlRed.CtrlONTimeCnt)
        {             
            //count the on time
            HEADLEDCtrlRed.CtrlONTimeCnt--;
            //check that on time over for state change
            if(HEADLEDCtrlRed.CtrlONTimeCnt==0)
            {
                //off the led 
                HEADREDLEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((HEADLEDCtrlRed.Offtime)&&(HEADLEDCtrlRed.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    HEADLEDCtrlRed.CtrlOFFTimeCnt=HEADLEDCtrlRed.Offtime;  
                    //check that it is a continues count
                    if(HEADLEDCtrlRed.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HEADLEDCtrlRed.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change in the state for off
                    HEADLEDCtrlRed.Type=LEDNOChange;
                }   
            }
        }
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(HEADLEDCtrlRed.CtrlOFFTimeCnt)
        {                
             //count the off time   
            HEADLEDCtrlRed.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(HEADLEDCtrlRed.CtrlONTimeCnt==0)
            {
                //on the led
                HEADREDLEDBRI(LEDON);
                //check that on time not 0 and blink count also not over
                if((HEADLEDCtrlRed.Ontime)&&(HEADLEDCtrlRed.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    HEADLEDCtrlRed.CtrlONTimeCnt=HEADLEDCtrlRed.Ontime;
                    //check that it is a continues count
                    if(HEADLEDCtrlRed.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HEADLEDCtrlRed.CtrlBlinkCnt--;
                    }
                }

                else
                {                 
                    //there after no change the state for on
                    HEADLEDCtrlRed.Type=LEDNOChange;
                }                
            }
        }       
    }
    
     //check that green led state change required
    if(HEADLEDCtrlGreen.Type)
    {
         //check led count reach to 0, to avoid the negative and wait for on time
        if(HEADLEDCtrlGreen.CtrlONTimeCnt)
        {             
            //count the on time
            HEADLEDCtrlGreen.CtrlONTimeCnt--;
            //check that on time over for state change
            if(HEADLEDCtrlGreen.CtrlONTimeCnt==0)
            {
                //off the led
                HEADGREENLEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((HEADLEDCtrlGreen.Offtime)&&(HEADLEDCtrlGreen.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    HEADLEDCtrlGreen.CtrlOFFTimeCnt=HEADLEDCtrlGreen.Offtime;  
                    //check that it is a continues count
                    if(HEADLEDCtrlGreen.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HEADLEDCtrlGreen.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change the state for off
                    HEADLEDCtrlGreen.Type=LEDNOChange;
                }   
            }
        }
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(HEADLEDCtrlGreen.CtrlOFFTimeCnt)
        {                
            //count the off time
            HEADLEDCtrlGreen.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(HEADLEDCtrlGreen.CtrlONTimeCnt==0)
            {
                //on the led
                HEADGREENLEDBRI(LEDON);
                 //check that on time not 0 and blink count also not over
                if((HEADLEDCtrlGreen.Ontime)&&(HEADLEDCtrlGreen.CtrlBlinkCnt))
                {
                    //load the on time for blink
                    HEADLEDCtrlGreen.CtrlONTimeCnt=HEADLEDCtrlGreen.Ontime;
                    //check that it is a continues count
                    if(HEADLEDCtrlGreen.CtrlBlinkCnt!=255)
                    {
                         //count the blink
                        HEADLEDCtrlGreen.CtrlBlinkCnt--;
                    }
                }

                else
                {                    
                    //there after no change the state for on
                    HEADLEDCtrlGreen.Type=LEDNOChange;
                }                
            }
        }       
    }
    
    //check that blue led state change required
    if(HEADLEDCtrlBlue.Type)
    {
        //check led count reach to 0, to avoid the negative and wait for on time
        if(HEADLEDCtrlBlue.CtrlONTimeCnt)
        {                
            //count the on time
            HEADLEDCtrlBlue.CtrlONTimeCnt--;
            //check that on time over for state change
            if(HEADLEDCtrlBlue.CtrlONTimeCnt==0)
            {
                //off the led
                HEADBLUELEDBRI(LEDOFF);
                //check that off time not 0 and blink count also not over
                if((HEADLEDCtrlBlue.Offtime)&&(HEADLEDCtrlBlue.CtrlBlinkCnt))
                {
                    //load the off time for blink
                    HEADLEDCtrlBlue.CtrlOFFTimeCnt=HEADLEDCtrlBlue.Offtime; 
                    //check that it is a continues count
                    if(HEADLEDCtrlBlue.CtrlBlinkCnt!=255)
                    {
                        //count the blink
                        HEADLEDCtrlBlue.CtrlBlinkCnt--;
                    }
                }

                else
                {
                    //there after no change the state for off
                    HEADLEDCtrlBlue.Type=LEDNOChange;
                }   
            }
        }
        
        //check led count reach to 0, to avoid the negative and wait for off time
        else if(HEADLEDCtrlBlue.CtrlOFFTimeCnt)
        {                
            //count the off time
            HEADLEDCtrlBlue.CtrlOFFTimeCnt--; 
            //check that on time over for state change
            if(HEADLEDCtrlBlue.CtrlONTimeCnt==0)
            {
                //on the led
                HEADBLUELEDBRI(LEDON);
                //check that on time not 0 and blink count also not over
                if((HEADLEDCtrlBlue.Ontime)&&(HEADLEDCtrlBlue.CtrlBlinkCnt))
                {
                     //load the on time for blink
                    HEADLEDCtrlBlue.CtrlONTimeCnt=HEADLEDCtrlBlue.Ontime;
                    //check that it is a continues count
                    if(HEADLEDCtrlBlue.CtrlBlinkCnt!=255)
                    {
                         //count the blink
                        HEADLEDCtrlBlue.CtrlBlinkCnt--;
                    }
                }

                else
                {       
                    //there after no change the state for on             
                    HEADLEDCtrlBlue.Type=LEDNOChange;
                }                
            }
        }       
    }
    
}

/********************************************************************//**
 * @brief       Setup the Tri Color
 * @param[in]   LED
*               LED color want to control
 *              Operation type
 *              LED on time
 *              LED Off Time
 *              LED blink limit
                LED Brightness    
 * @return      0 error
 *              1 no error
 *********************************************************************/
uint8_t SetUPTriLEDService(uint8_t LED, uint8_t LEDColor,uint8_t OperType,uint8_t LEDOnTime,uint8_t LEDOffTime,uint8_t LEDBlinkCnt, uint8_t LEDBrightness)
{
    // Get the LED want to set
    switch (LED)            
    {
        // HVPS LED
        case HVPS_LED: 
            // Get the color of the LED need to set
            switch (LEDColor)
            {          
                // RED LED control
                case REDLED:
                    // LED operation type
                    switch (OperType)
                    {
                        // Don't change the LED state
                        case LEDNOChange:  
                            // Set the RED LED operation type as no change
                            HVPSLEDCtrlRed.Type = LEDNOChange;                            
                            break;
                        // On the LED continuously        
                        case LEDONConu:  
                            // On the HVPS RED LED
                            HVPSREDLEDBRI(LEDBrightness);
                            // Keep the HVPS RED LED as no change
                            HVPSLEDCtrlRed.Type = LEDNOChange;                            
                            HVPSLEDCtrlRed.CtrlBlinkCnt = 255;                            
                            break;
                        // Off the LED continuously
                        case LEDOFFConu:
                            // Off the HVPS RED LED
                            HVPSREDLEDBRI(LEDOFF);
                            // Keep the HVPS RED LED as no change
                            HVPSLEDCtrlRed.Type = LEDNOChange;                            
                            HVPSLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;
                        //Blink the LED continuously
                        case LEDBlinkConu:
                            //on the red LED
                            HVPSREDLEDBRI(LEDBrightness);
                            //toggle the state depending on & off time.
                            //continue the operation
                            HVPSLEDCtrlRed.Type = LEDBlinkConu;
                            //start the on timer because the LED initial state is on 
                            HVPSLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;
                            //Load the on time and off time
                            HVPSLEDCtrlRed.Ontime = LEDOnTime; 
                            //reset the off timer to start the timer after 
                            //the on timer finished 
                            HVPSLEDCtrlRed.Offtime = LEDOffTime;                              
                            HVPSLEDCtrlRed.CtrlOFFTimeCnt = 0;                            
                            HVPSLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        //On the LED with limited amount of time
                        case LEDONLimit:
                            //on the red LED
                            HVPSREDLEDBRI(LEDBrightness);
                            //set the type as limited on
                            HVPSLEDCtrlRed.Type = LEDONLimit;
                            //start the on timer because the LED is on
                            HVPSLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;
                            //reset the on time and off time to finish the
                            //with off state continue operation after on time over
                            HVPSLEDCtrlRed.Ontime = 0;
                            HVPSLEDCtrlRed.Offtime = 0;
                            //reset the off timer, because go to type as No change
                            HVPSLEDCtrlRed.CtrlOFFTimeCnt = 0;                            
                            HVPSLEDCtrlRed.CtrlBlinkCnt = 255;                            
                            break;

                        //Off the LED with limited amount of time
                        case LEDOFFLimit:
                            //off the red LED
                            HVPSREDLEDBRI(LEDOFF);
                            //set the type as limited off
                            HVPSLEDCtrlRed.Type = LEDOFFLimit;
                            //reset the off timer, because go to type as No change
                            HVPSLEDCtrlRed.CtrlONTimeCnt = 0;
                            //reset the on time and off time to finish the
                            //with off state continue operation after on time over
                            HVPSLEDCtrlRed.Ontime = 0;                            
                            HVPSLEDCtrlRed.Offtime = 0;     
                            //start the off timer because the LED is off 
                            HVPSLEDCtrlRed.CtrlOFFTimeCnt = LEDOffTime;                               
                            HVPSLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        // Blink the LED with limited amount of time
                        case LEDBlinkLimit:
                            //on the red LED
                            HVPSREDLEDBRI(LEDBrightness);
                            //toggle the state depending on & off time.
                            //repeat the operation until limited amount of time
                            HVPSLEDCtrlRed.Type = LEDBlinkLimit;     
                            //start the on timer because the LED initial state is on
                            HVPSLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;
                            //Load the on time and off time
                            HVPSLEDCtrlRed.Ontime = LEDOnTime;                            
                            HVPSLEDCtrlRed.Offtime = LEDOffTime;
                            //reset the off timer to start the timer after
                            //the on timer finished
                            HVPSLEDCtrlRed.CtrlOFFTimeCnt = 0;
                            //set to repeat count limit
                            HVPSLEDCtrlRed.CtrlBlinkCnt = LEDBlinkCnt;                            
                            break;

                        default:
                            //wrong operation type
                            return 0;                            
                    }

                    break;

                //Green led control
                case GREENLED:
                    //LED operation type
                    switch (OperType)
                    {    
                        //don't change the led state
                        case LEDNOChange:
                            //set green led operation type as no change
                            HVPSLEDCtrlGreen.Type = LEDNOChange;                            
                            break;

                        //On the LED continuously
                        case LEDONConu:
                            //on the green LED and keep that as no change
                            HVPSGREENLEDBRI(LEDBrightness);                            
                            HVPSLEDCtrlGreen.Type = LEDNOChange;                            
                            HVPSLEDCtrlGreen.CtrlBlinkCnt = 255;                            
                            break;

                        //Off the LED continuously
                        case LEDOFFConu:    
                            //off the green LED and keep that as no change
                            HVPSGREENLEDBRI(LEDOFF);                            
                            HVPSLEDCtrlGreen.Type = LEDNOChange;
                            HVPSLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                      //Blink the LED continuously
                            HVPSGREENLEDBRI(LEDBrightness);                                  //on the green LED
                            HVPSLEDCtrlGreen.Type = LEDBlinkConu;               //toggle the state depending on & off time. continue the operation
                            HVPSLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED initial state is on    
                            HVPSLEDCtrlGreen.Ontime = LEDOnTime;                //Load the on time and off time
                            HVPSLEDCtrlGreen.Offtime = LEDOffTime;
                            HVPSLEDCtrlGreen.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished
                            HVPSLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                        //On the LED with limited amount of time               
                            HVPSGREENLEDBRI(LEDBrightness);                                  //on the green LED
                            HVPSLEDCtrlGreen.Type = LEDONLimit;                 //set the type as limited on
                            HVPSLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED is on
                            HVPSLEDCtrlGreen.Ontime = 0;                        //reset the on time and off time to finish the 
                            HVPSLEDCtrlGreen.Offtime = 0;                       //with off state continue operation after on time over
                            HVPSLEDCtrlGreen.CtrlOFFTimeCnt = 0;                //reset the off timer, because go to type as No change
                            HVPSLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                       //On the LED with limited amount of time
                            HVPSGREENLEDBRI(LEDOFF);                                 //off the green LED                
                            HVPSLEDCtrlGreen.Type = LEDOFFLimit;                //set the type as limited off
                            HVPSLEDCtrlGreen.CtrlONTimeCnt = 0;                 //reset the off timer, because go to type as No change                          
                            HVPSLEDCtrlGreen.Ontime = 0;                        //reset the on time and off time to finish the 
                                                                                //with off state continue operation after on time over    
                            HVPSLEDCtrlGreen.Offtime = 0;
                            HVPSLEDCtrlGreen.CtrlOFFTimeCnt = LEDOffTime;       //start the off timer because the LED is off
                            HVPSLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                      //Blink the LED with limited amount of time
                            HVPSGREENLEDBRI(LEDBrightness);                                 //on the green LED 
                            HVPSLEDCtrlGreen.Type = LEDBlinkLimit;              //toggle the state depending on & off time,repeat the operation until limited amount of time
                            HVPSLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED initial state is on
                            HVPSLEDCtrlGreen.Ontime = LEDOnTime;                //Load the on time and off time
                            HVPSLEDCtrlGreen.Offtime = LEDOffTime;              
                            HVPSLEDCtrlGreen.CtrlOFFTimeCnt = 0;                //reset the off timer to start the timer after the on timer finished
                            HVPSLEDCtrlGreen.CtrlBlinkCnt = LEDBlinkCnt;        //set to repeat count limit
                            break;

                        default:
                            return 0;
                    }

                    break;

                case BLUELED:                                                   //Blue led control
                    switch (OperType) {                                         //LED operation type
                        case LEDNOChange:                                       //don't change the led state
                            HVPSLEDCtrlBlue.Type = LEDNOChange;                  //set blue led operation type as no change
                            break;  

                        case LEDONConu:                                         //On the LED continuously
                            HVPSBLUELEDBRI(LEDBrightness);                                   //on the blue LED and keep that as no change                    
                            HVPSLEDCtrlBlue.Type = LEDNOChange;         
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                        //Off the LED continuously
                            HVPSBLUELEDBRI(LEDOFF);                                  //off the blue LED and keep that as no change
                            HVPSLEDCtrlBlue.Type = LEDNOChange;                 
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                      //Blink the LED continuously
                            HVPSBLUELEDBRI(LEDBrightness);                                   //on the blue LED
                            HVPSLEDCtrlBlue.Type = LEDBlinkConu;                //toggle the state depending on & off time. continue the operation
                            HVPSLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED initial state is on         
                            HVPSLEDCtrlBlue.Ontime = LEDOnTime;                 //Load the on time and off time
                            HVPSLEDCtrlBlue.Offtime = LEDOffTime;
                            HVPSLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                        //On the LED with limited amount of time
                            HVPSBLUELEDBRI(LEDBrightness);                                    //on the blue LED           
                            HVPSLEDCtrlBlue.Type = LEDONLimit;                   //set the type as limited on
                            HVPSLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED is on
                            HVPSLEDCtrlBlue.Ontime = 0;                         //reset the on time and off time to finish the
                            HVPSLEDCtrlBlue.Offtime = 0;                        //with off state continue operation after on time over
                            HVPSLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer, because go to type as No change
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                       //Off the LED with limited amount of time
                            HVPSBLUELEDBRI(LEDOFF);                                   //off the green LED
                            HVPSLEDCtrlBlue.Type = LEDOFFLimit;                  //set the type as limited off
                            HVPSLEDCtrlBlue.CtrlONTimeCnt = 0;                  //reset the off timer, because go to type as No change
                            HVPSLEDCtrlBlue.Ontime = 0;                         //reset the on time and off time to finish the 
                            HVPSLEDCtrlBlue.Offtime = 0;                        //with off state continue operation after on time over
                            HVPSLEDCtrlBlue.CtrlOFFTimeCnt = LEDOffTime;          //start the off timer because the LED is off
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                     //Blink the LED with limited amount of time    
                            HVPSBLUELEDBRI(LEDBrightness);                                   //on the blue LED
                            HVPSLEDCtrlBlue.Type = LEDBlinkLimit;               //toggle the state depending on & off time, repeat the operation until limited amount of time
                            HVPSLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED initial state is on         
                            HVPSLEDCtrlBlue.Ontime = LEDOnTime;                   //Load the on time and off time
                            HVPSLEDCtrlBlue.Offtime = LEDOffTime;
                            HVPSLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished     
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = LEDBlinkCnt;          //set to repeat count limit
                            break;

                        default:
                            return 0;                                           //wrong operation type                  
                    }

                default:
                    return 0;
            }
            break;
        case CHIL_LED:                                                      // Chiller led
            switch (LEDColor) {                                             // Get the color of the LED need to set 
                case REDLED:                                                // RED LED control
                    switch (OperType) {                                     // LED operation type
                        case LEDNOChange:                                   // Don't change the LED state
                            CHILLEDCtrlRed.Type = LEDNOChange;              // Set the RED LED operation type as no change
                            break;

                        case LEDONConu:                                     // On the LED continuously
                            CHILREDLEDBRI(LEDBrightness);                                // On the HVPS RED LED
                            CHILLEDCtrlRed.Type = LEDNOChange;              // Keep the HVPS RED LED as no change
                            CHILLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                    // Off the LED continuously
                            CHILREDLEDBRI(LEDOFF);                               // Off the HVPS RED LED
                            CHILLEDCtrlRed.Type = LEDNOChange;              // Keep the HVPS RED LED as no change
                            CHILLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                  //Blink the LED continuously
                            CHILREDLEDBRI(LEDBrightness);                                //on the red LED
                            CHILLEDCtrlRed.Type = LEDBlinkConu;             //toggle the state depending on & off time. continue the operation
                            CHILLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;       //start the on timer because the LED initial state is on
                            CHILLEDCtrlRed.Ontime = LEDOnTime;              //Load the on time and off time       
                            CHILLEDCtrlRed.Offtime = LEDOffTime;             //reset the off timer to start the timer after the on timer finished  
                            CHILLEDCtrlRed.CtrlOFFTimeCnt = 0;
                            CHILLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                    //On the LED with limited amount of time
                            CHILREDLEDBRI(LEDBrightness);                                //on the red LED
                            CHILLEDCtrlRed.Type = LEDONLimit;               //set the type as limited on
                            CHILLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;       //start the on timer because the LED is on
                            CHILLEDCtrlRed.Ontime = 0;                      //reset the on time and off time to finish the 
                                                                            //with off state continue operation after on time over
                            CHILLEDCtrlRed.Offtime = 0;
                            CHILLEDCtrlRed.CtrlOFFTimeCnt = 0;              //reset the off timer, because go to type as No change
                            CHILLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                    //Off the LED with limited amount of time
                            CHILREDLEDBRI(LEDOFF);                                //off the red LED
                            CHILLEDCtrlRed.Type = LEDOFFLimit;               //set the type as limited off
                            CHILLEDCtrlRed.CtrlONTimeCnt = 0;                //reset the off timer, because go to type as No change
                            CHILLEDCtrlRed.Ontime = 0;                       //reset the on time and off time to finish the 
                                                                             //with off state continue operation after on time over
                            CHILLEDCtrlRed.Offtime = 0;                     
                            CHILLEDCtrlRed.CtrlOFFTimeCnt = LEDOffTime;      //start the off timer because the LED is off    
                            CHILLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                 // Blink the LED with limited amount of time
                            CHILREDLEDBRI(LEDBrightness);                                //on the red LED    
                            CHILLEDCtrlRed.Type = LEDBlinkLimit;            //toggle the state depending on & off time. repeat the operation until limited amount of time 
                            CHILLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;       //start the on timer because the LED initial state is on
                            CHILLEDCtrlRed.Ontime = LEDOnTime;              //Load the on time and off time
                            CHILLEDCtrlRed.Offtime = LEDOffTime;
                            CHILLEDCtrlRed.CtrlOFFTimeCnt = 0;              //reset the off timer to start the timer after the on timer finished  
                            CHILLEDCtrlRed.CtrlBlinkCnt = LEDBlinkCnt;      //set to repeat count limit
                            break;

                        default:
                            return 0;                                       //wrong operation type
                    }

                    break;

                case GREENLED:                                                //Green led control
                    switch (OperType) {                                       //LED operation type  
                        case LEDNOChange:                                     //don't change the led state
                            CHILLEDCtrlGreen.Type = LEDNOChange;              //set green led operation type as no change
                            break;

                        case LEDONConu:                                         //On the LED continuously
                            CHILGREENLEDBRI(LEDBrightness);                                  //on the green LED and keep that as no change
                            CHILLEDCtrlGreen.Type = LEDNOChange;
                            CHILLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                        //Off the LED continuously
                            CHILGREENLEDBRI(LEDOFF);                                 //off the green LED and keep that as no change
                            CHILLEDCtrlGreen.Type = LEDNOChange;
                            CHILLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                      //Blink the LED continuously
                            CHILGREENLEDBRI(LEDBrightness);                                  //on the green LED
                            CHILLEDCtrlGreen.Type = LEDBlinkConu;               //toggle the state depending on & off time. continue the operation
                            CHILLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED initial state is on    
                            CHILLEDCtrlGreen.Ontime = LEDOnTime;                //Load the on time and off time
                            CHILLEDCtrlGreen.Offtime = LEDOffTime;
                            CHILLEDCtrlGreen.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished
                            CHILLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                        //On the LED with limited amount of time               
                            CHILGREENLEDBRI(LEDBrightness);                                  //on the green LED
                            CHILLEDCtrlGreen.Type = LEDONLimit;                 //set the type as limited on
                            CHILLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED is on
                            CHILLEDCtrlGreen.Ontime = 0;                        //reset the on time and off time to finish the 
                            CHILLEDCtrlGreen.Offtime = 0;                       //with off state continue operation after on time over
                            CHILLEDCtrlGreen.CtrlOFFTimeCnt = 0;                //reset the off timer, because go to type as No change
                            CHILLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                       //On the LED with limited amount of time
                            CHILGREENLEDBRI(LEDOFF);                                 //off the green LED                
                            CHILLEDCtrlGreen.Type = LEDOFFLimit;                //set the type as limited off
                            CHILLEDCtrlGreen.CtrlONTimeCnt = 0;                 //reset the off timer, because go to type as No change                          
                            CHILLEDCtrlGreen.Ontime = 0;                        //reset the on time and off time to finish the 
                                                                                //with off state continue operation after on time over    
                            CHILLEDCtrlGreen.Offtime = 0;
                            CHILLEDCtrlGreen.CtrlOFFTimeCnt = LEDOffTime;       //start the off timer because the LED is off
                            CHILLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                      //Blink the LED with limited amount of time
                            CHILGREENLEDBRI(LEDBrightness);                                 //on the green LED 
                            CHILLEDCtrlGreen.Type = LEDBlinkLimit;              //toggle the state depending on & off time,repeat the operation until limited amount of time
                            CHILLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED initial state is on
                            CHILLEDCtrlGreen.Ontime = LEDOnTime;                //Load the on time and off time
                            CHILLEDCtrlGreen.Offtime = LEDOffTime;              
                            CHILLEDCtrlGreen.CtrlOFFTimeCnt = 0;                //reset the off timer to start the timer after the on timer finished
                            CHILLEDCtrlGreen.CtrlBlinkCnt = LEDBlinkCnt;        //set to repeat count limit
                            break;

                        default:
                            return 0;
                    }

                    break;

                case BLUELED:                                                   //Blue led control
                    switch (OperType) {                                         //LED operation type
                        case LEDNOChange:                                       //don't change the led state
                            CHILLEDCtrlBlue.Type = LEDNOChange;                  //set blue led operation type as no change
                            break;  

                        case LEDONConu:                                         //On the LED continuously
                            CHILBLUELEDBRI(LEDBrightness);                                   //on the blue LED and keep that as no change                    
                            CHILLEDCtrlBlue.Type = LEDNOChange;         
                            CHILLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                        //Off the LED continuously
                            CHILBLUELEDBRI(LEDOFF);                                  //off the blue LED and keep that as no change
                            CHILLEDCtrlBlue.Type = LEDNOChange;                 
                            CHILLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                      //Blink the LED continuously
                            CHILBLUELEDBRI(LEDBrightness);                                   //on the blue LED
                            CHILLEDCtrlBlue.Type = LEDBlinkConu;                //toggle the state depending on & off time. continue the operation
                            CHILLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED initial state is on         
                            CHILLEDCtrlBlue.Ontime = LEDOnTime;                 //Load the on time and off time
                            CHILLEDCtrlBlue.Offtime = LEDOffTime;
                            CHILLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished
                            CHILLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                        //On the LED with limited amount of time
                            CHILBLUELEDBRI(LEDBrightness);                                    //on the blue LED           
                            CHILLEDCtrlBlue.Type = LEDONLimit;                   //set the type as limited on
                            CHILLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED is on
                            CHILLEDCtrlBlue.Ontime = 0;                         //reset the on time and off time to finish the
                            CHILLEDCtrlBlue.Offtime = 0;                        //with off state continue operation after on time over
                            CHILLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer, because go to type as No change
                            CHILLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                       //Off the LED with limited amount of time
                            CHILBLUELEDBRI(LEDOFF);                                   //off the green LED
                            CHILLEDCtrlBlue.Type = LEDOFFLimit;                  //set the type as limited off
                            CHILLEDCtrlBlue.CtrlONTimeCnt = 0;                  //reset the off timer, because go to type as No change
                            CHILLEDCtrlBlue.Ontime = 0;                         //reset the on time and off time to finish the 
                            CHILLEDCtrlBlue.Offtime = 0;                        //with off state continue operation after on time over
                            CHILLEDCtrlBlue.CtrlOFFTimeCnt = LEDOffTime;          //start the off timer because the LED is off
                            CHILLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                     //Blink the LED with limited amount of time    
                            CHILBLUELEDBRI(LEDBrightness);                                   //on the blue LED
                            CHILLEDCtrlBlue.Type = LEDBlinkLimit;               //toggle the state depending on & off time, repeat the operation until limited amount of time
                            CHILLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED initial state is on         
                            CHILLEDCtrlBlue.Ontime = LEDOnTime;                   //Load the on time and off time
                            CHILLEDCtrlBlue.Offtime = LEDOffTime;
                            CHILLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished     
                            CHILLEDCtrlBlue.CtrlBlinkCnt = LEDBlinkCnt;          //set to repeat count limit
                            break;

                        default:
                            return 0;                                           //wrong operation type                  
                    }

                default:
                    return 0;
            }
            break;
            
        case HEAD_LED:                                                      // Head LED
            switch (LEDColor) {                                             // Get the color of the LED need to set 
                case REDLED:                                                // RED LED control
                    switch (OperType) {                                     // LED operation type
                        case LEDNOChange:                                   // Don't change the LED state
                            HEADLEDCtrlRed.Type = LEDNOChange;              // Set the RED LED operation type as no change
                            break;

                        case LEDONConu:                                     // On the LED continuously
                            HEADREDLEDBRI(LEDBrightness);                                // On the HVPS RED LED
                            HEADLEDCtrlRed.Type = LEDNOChange;              // Keep the HVPS RED LED as no change
                            HEADLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                    // Off the LED continuously
                            HEADREDLEDBRI(LEDOFF);                               // Off the HVPS RED LED
                            HEADLEDCtrlRed.Type = LEDNOChange;              // Keep the HVPS RED LED as no change
                            HEADLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                  //Blink the LED continuously
                            HEADREDLEDBRI(LEDBrightness);                                //on the red LED
                            HEADLEDCtrlRed.Type = LEDBlinkConu;             //toggle the state depending on & off time. continue the operation
                            HEADLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;       //start the on timer because the LED initial state is on
                            HEADLEDCtrlRed.Ontime = LEDOnTime;              //Load the on time and off time       
                            HEADLEDCtrlRed.Offtime = LEDOffTime;             //reset the off timer to start the timer after the on timer finished  
                            HEADLEDCtrlRed.CtrlOFFTimeCnt = 0;
                            HEADLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                    //On the LED with limited amount of time
                            HEADREDLEDBRI(LEDBrightness);                                //on the red LED
                            HEADLEDCtrlRed.Type = LEDONLimit;               //set the type as limited on
                            HEADLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;       //start the on timer because the LED is on
                            HEADLEDCtrlRed.Ontime = 0;                      //reset the on time and off time to finish the 
                                                                            //with off state continue operation after on time over
                            HEADLEDCtrlRed.Offtime = 0;
                            HEADLEDCtrlRed.CtrlOFFTimeCnt = 0;              //reset the off timer, because go to type as No change
                            HEADLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                    //Off the LED with limited amount of time
                            HEADREDLEDBRI(LEDOFF);                                //off the red LED
                            HEADLEDCtrlRed.Type = LEDOFFLimit;               //set the type as limited off
                            HEADLEDCtrlRed.CtrlONTimeCnt = 0;                //reset the off timer, because go to type as No change
                            HEADLEDCtrlRed.Ontime = 0;                       //reset the on time and off time to finish the 
                                                                             //with off state continue operation after on time over
                            HEADLEDCtrlRed.Offtime = 0;                     
                            HEADLEDCtrlRed.CtrlOFFTimeCnt = LEDOffTime;      //start the off timer because the LED is off    
                            HEADLEDCtrlRed.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                 // Blink the LED with limited amount of time
                            HEADREDLEDBRI(LEDBrightness);                                //on the red LED    
                            HEADLEDCtrlRed.Type = LEDBlinkLimit;            //toggle the state depending on & off time. repeat the operation until limited amount of time 
                            HEADLEDCtrlRed.CtrlONTimeCnt = LEDOnTime;       //start the on timer because the LED initial state is on
                            HEADLEDCtrlRed.Ontime = LEDOnTime;              //Load the on time and off time
                            HEADLEDCtrlRed.Offtime = LEDOffTime;
                            HEADLEDCtrlRed.CtrlOFFTimeCnt = 0;              //reset the off timer to start the timer after the on timer finished  
                            HEADLEDCtrlRed.CtrlBlinkCnt = LEDBlinkCnt;      //set to repeat count limit
                            break;

                        default:
                            return 0;                                       //wrong operation type
                    }

                    break;

                case GREENLED:                                                //Green led control
                    switch (OperType) {                                       //LED operation type  
                        case LEDNOChange:                                     //don't change the led state
                            HEADLEDCtrlGreen.Type = LEDNOChange;              //set green led operation type as no change
                            break;

                        case LEDONConu:                                         //On the LED continuously
                            HEADGREENLEDBRI(LEDBrightness);                                  //on the green LED and keep that as no change
                            HEADLEDCtrlGreen.Type = LEDNOChange;
                            HEADLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                        //Off the LED continuously
                            HEADGREENLEDBRI(LEDOFF);                                 //off the green LED and keep that as no change
                            HEADLEDCtrlGreen.Type = LEDNOChange;
                            HEADLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                      //Blink the LED continuously
                            HEADGREENLEDBRI(LEDBrightness);                                  //on the green LED
                            HEADLEDCtrlGreen.Type = LEDBlinkConu;               //toggle the state depending on & off time. continue the operation
                            HEADLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED initial state is on    
                            HEADLEDCtrlGreen.Ontime = LEDOnTime;                //Load the on time and off time
                            HEADLEDCtrlGreen.Offtime = LEDOffTime;
                            HEADLEDCtrlGreen.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished
                            HEADLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                        //On the LED with limited amount of time               
                            HEADGREENLEDBRI(LEDBrightness);                                  //on the green LED
                            HEADLEDCtrlGreen.Type = LEDONLimit;                 //set the type as limited on
                            HEADLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED is on
                            HEADLEDCtrlGreen.Ontime = 0;                        //reset the on time and off time to finish the 
                            HEADLEDCtrlGreen.Offtime = 0;                       //with off state continue operation after on time over
                            HEADLEDCtrlGreen.CtrlOFFTimeCnt = 0;                //reset the off timer, because go to type as No change
                            HEADLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                       //On the LED with limited amount of time
                            HEADGREENLEDBRI(LEDOFF);                                 //off the green LED                
                            HEADLEDCtrlGreen.Type = LEDOFFLimit;                //set the type as limited off
                            HEADLEDCtrlGreen.CtrlONTimeCnt = 0;                 //reset the off timer, because go to type as No change                          
                            HEADLEDCtrlGreen.Ontime = 0;                        //reset the on time and off time to finish the 
                                                                                //with off state continue operation after on time over    
                            HEADLEDCtrlGreen.Offtime = 0;
                            HEADLEDCtrlGreen.CtrlOFFTimeCnt = LEDOffTime;       //start the off timer because the LED is off
                            HEADLEDCtrlGreen.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                      //Blink the LED with limited amount of time
                            HEADGREENLEDBRI(LEDBrightness);                                 //on the green LED 
                            HEADLEDCtrlGreen.Type = LEDBlinkLimit;              //toggle the state depending on & off time,repeat the operation until limited amount of time
                            HEADLEDCtrlGreen.CtrlONTimeCnt = LEDOnTime;         //start the on timer because the LED initial state is on
                            HEADLEDCtrlGreen.Ontime = LEDOnTime;                //Load the on time and off time
                            HEADLEDCtrlGreen.Offtime = LEDOffTime;              
                            HEADLEDCtrlGreen.CtrlOFFTimeCnt = 0;                //reset the off timer to start the timer after the on timer finished
                            HEADLEDCtrlGreen.CtrlBlinkCnt = LEDBlinkCnt;        //set to repeat count limit
                            break;

                        default:
                            return 0;
                    }

                    break;

                case BLUELED:                                                   //Blue led control
                    switch (OperType) {                                         //LED operation type
                        case LEDNOChange:                                       //don't change the led state
                            HEADLEDCtrlBlue.Type = LEDNOChange;                  //set blue led operation type as no change
                            break;  

                        case LEDONConu:                                         //On the LED continuously
                            HEADBLUELEDBRI(LEDBrightness);                                   //on the blue LED and keep that as no change                    
                            HEADLEDCtrlBlue.Type = LEDNOChange;         
                            HEADLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFConu:                                        //Off the LED continuously
                            HEADBLUELEDBRI(LEDOFF);                                  //off the blue LED and keep that as no change
                            HVPSLEDCtrlBlue.Type = LEDNOChange;                 
                            HVPSLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkConu:                                      //Blink the LED continuously
                            HEADBLUELEDBRI(LEDBrightness);                                   //on the blue LED
                            HEADLEDCtrlBlue.Type = LEDBlinkConu;                //toggle the state depending on & off time. continue the operation
                            HEADLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED initial state is on         
                            HEADLEDCtrlBlue.Ontime = LEDOnTime;                 //Load the on time and off time
                            HEADLEDCtrlBlue.Offtime = LEDOffTime;
                            HEADLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished
                            HEADLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDONLimit:                                        //On the LED with limited amount of time
                            HEADBLUELEDBRI(LEDBrightness);                                    //on the blue LED           
                            HEADLEDCtrlBlue.Type = LEDONLimit;                   //set the type as limited on
                            HEADLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED is on
                            HEADLEDCtrlBlue.Ontime = 0;                         //reset the on time and off time to finish the
                            HEADLEDCtrlBlue.Offtime = 0;                        //with off state continue operation after on time over
                            HEADLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer, because go to type as No change
                            HEADLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDOFFLimit:                                       //Off the LED with limited amount of time
                            HEADBLUELEDBRI(LEDOFF);                                   //off the green LED
                            HEADLEDCtrlBlue.Type = LEDOFFLimit;                  //set the type as limited off
                            HEADLEDCtrlBlue.CtrlONTimeCnt = 0;                  //reset the off timer, because go to type as No change
                            HEADLEDCtrlBlue.Ontime = 0;                         //reset the on time and off time to finish the 
                            HEADLEDCtrlBlue.Offtime = 0;                        //with off state continue operation after on time over
                            HEADLEDCtrlBlue.CtrlOFFTimeCnt = LEDOffTime;          //start the off timer because the LED is off
                            HEADLEDCtrlBlue.CtrlBlinkCnt = 255;
                            break;

                        case LEDBlinkLimit:                                     //Blink the LED with limited amount of time    
                            HEADBLUELEDBRI(LEDBrightness);                                   //on the blue LED
                            HEADLEDCtrlBlue.Type = LEDBlinkLimit;               //toggle the state depending on & off time, repeat the operation until limited amount of time
                            HEADLEDCtrlBlue.CtrlONTimeCnt = LEDOnTime;          //start the on timer because the LED initial state is on         
                            HEADLEDCtrlBlue.Ontime = LEDOnTime;                   //Load the on time and off time
                            HEADLEDCtrlBlue.Offtime = LEDOffTime;
                            HEADLEDCtrlBlue.CtrlOFFTimeCnt = 0;                 //reset the off timer to start the timer after the on timer finished     
                            HEADLEDCtrlBlue.CtrlBlinkCnt = LEDBlinkCnt;          //set to repeat count limit
                            break;

                        default:
                            return 0;                                           //wrong operation type                  
                    }

                default:
                    return 0;
            }
            break;
            
            

    }
    
    
    return 1;
}













/********************************************************************
 * @brief       count the Tri LED service period.
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void TRILEDServicePeriod()
{
    if(TRILEDServicePeriodcount)													//check that counter is 0 to avoid to got to negative
    {
        TRILEDServicePeriodcount--;												//decraese the counter.
    }
}

/********************************************************************
 * @brief       Get the Tri LED service period over status.
 * @param[in]   NONE
 * @return      Is period over.
 *              - 0=Not over
 *              - 1=Over
 *********************************************************************/
uint8_t TRILEDServicePeriodStatus()
{
    if(TRILEDServicePeriodcount)													//check that counter is not 0
    {
        return 0;																//return not finish
    }
    return 1;																	// return finish
}

/********************************************************************
 * @brief       Start the Tri LED service period Counter.
 * @param[in]   NONE
 * @return      NONE
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 *********************************************************************/
void TRILEDServicePeriodStart()
{
    TRILEDServicePeriodcount	=	TRILEDPeriod;										//update the Tri led service period to start the period counter
}

/********************************************************************
 * @brief       Start the HVPS White LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSWhiteLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the HVPS Red LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSRedLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the HVPS Red LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSRedLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the HVPS Blue LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSBlueLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the HVPS Blue LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSBlueLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the HVPS Green LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSGreenLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the HVPS Green LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSGreenLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDBlinkConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the HVPS Yellow LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSYellowLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the HVPS Yellow LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSYellowLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDBlinkConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the HVPS Yellow LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSOrangeLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDONConu,1,1,255,100);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,2);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDONConu,1,1,255,10);
}

/********************************************************************
 * @brief       Start the HVPS Yellow LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HVPSOrangeLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HVPS_LED, REDLED,LEDBlinkConu,1,1,255,100);
    SetUPTriLEDService(HVPS_LED, BLUELED,LEDOFFConu,1,1,255,2);
    SetUPTriLEDService(HVPS_LED, GREENLED,LEDBlinkConu,1,1,255,10);
}

/********************************************************************
 * @brief       Start the Chiller White LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILWhiteLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Chiller Red LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILRedLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Chiller Red LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILRedLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Chiller Blue LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILBlueLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Chiller Blue LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILBlueLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Chiller Green LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILGreenLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Chiller Green LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILGreenLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDBlinkConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Chiller Yellow LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILYellowLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Chiller Yellow LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILYellowLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDBlinkConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Chiller Yellow LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILOrangeLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDONConu,1,1,255,100);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,2);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDONConu,1,1,255,10);
}

/********************************************************************
 * @brief       Start the Chiller Yellow LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void CHILOrangeLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(CHIL_LED, REDLED,LEDBlinkConu,1,1,255,100);
    SetUPTriLEDService(CHIL_LED, BLUELED,LEDOFFConu,1,1,255,2);
    SetUPTriLEDService(CHIL_LED, GREENLED,LEDBlinkConu,1,1,255,10);
}

/********************************************************************
 * @brief       Start the Head White LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADWhiteLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Head Red LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADRedLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Head Red LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADRedLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Head Blue LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADBlueLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Head Blue LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADBlueLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDOFFConu,1,1,255,LEDOFF);
}

/********************************************************************
 * @brief       Start the Head Green LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADGreenLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Head Green LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADGreenLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDBlinkConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Head Yellow LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADYellowLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDONConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDONConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Head Yellow LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADYellowLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDBlinkConu,1,1,255,LEDON);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,LEDOFF);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDBlinkConu,1,1,255,LEDON);
}

/********************************************************************
 * @brief       Start the Head Yellow LED on
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADOrangeLEDON()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDONConu,1,1,255,100);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,2);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDONConu,1,1,255,10);
}

/********************************************************************
 * @brief       Start the Head Yellow LED blink
 * @param[in]   NONE
 * @return      NONE
 *********************************************************************/
void HEADOrangeLEDBlink()
{
    //it was continuous blink
    SetUPTriLEDService(HEAD_LED, REDLED,LEDBlinkConu,1,1,255,100);
    SetUPTriLEDService(HEAD_LED, BLUELED,LEDOFFConu,1,1,255,2);
    SetUPTriLEDService(HEAD_LED, GREENLED,LEDBlinkConu,1,1,255,10);
}

/*void FrontLEDPanel(uint8_t HeadColor, uint8_t ChillerColor, uint8_t HVPSColor )
{
    switch(HeadColor)
    {
        case 'R':
            
            break;
    }
    HEADRedLEDON();
}
*/

