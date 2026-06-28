// --- الكود الكامل والنهائي: بلوتوث + ألتراسونيك ذكي ---

// دبابيس التحكم بالمحركات L293D
const int PWM2A = 11;      // M1
const int PWM2B = 3;       // M2  
const int PWM0A = 6;       // M3 
const int PWM0B = 5;       // M4

const int DIR_CLK = 4;     
const int DIR_EN = 7;      
const int DATA = 8;        
const int DIR_LATCH = 12;  

// دبابيس حساس الألتراسونيك
const int Trig = A2;       
const int Echo = A3;       

// قيم اتجاهات الحركة للدرع
const int Forward = 39;    
const int Back = 216;      
const int Left = 116;      
const int Right = 139;     
const int Stop = 0;        
const int L_turn = 106;    
const int R_turn = 149;    

// السرعة (بين 1 و 255)
int Speed1 = 180;
int Speed2 = 180;
int Speed3 = 180;
int Speed4 = 180;

int distance = 0;           
char serialData;            
char cmd = 'S'; // تبدأ السيارة متوقفة

void setup() 
{
    Serial.begin(9600); // سرعة البلوتوث

    pinMode(DIR_CLK,OUTPUT);
    pinMode(DATA,OUTPUT);
    pinMode(DIR_EN,OUTPUT);
    pinMode(DIR_LATCH,OUTPUT);
    pinMode(PWM0B,OUTPUT);
    pinMode(PWM0A,OUTPUT);
    pinMode(PWM2A,OUTPUT);
    pinMode(PWM2B,OUTPUT);

    pinMode(Trig,OUTPUT);
    pinMode(Echo,INPUT);
    
    digitalWrite(DIR_EN, LOW); // تفعيل لوحة المحركات
} 

void loop()
{
    // 1. قراءة المسافة من الحساس أولاً
    distance = SR04(Trig, Echo);       
    
    // 2. قراءة أوامر البلوتوث من الهاتف
    HC05(); 
}

// دالة قياس المسافة بالألتراسونيك
int SR04(int TrigPin, int EchoPin)
{
    digitalWrite(TrigPin, LOW);     
    delayMicroseconds(2);       
    digitalWrite(TrigPin, HIGH);    
    delayMicroseconds(10);      
    digitalWrite(TrigPin, LOW);     

    float cm = pulseIn(EchoPin, HIGH, 30000) / 58; // إضافة Timeout لتجنب تعليق الكود
    if (cm == 0) cm = 999; // إذا لم يقرأ الحساس اعتبر المسافة آمنة لتجنب التجمد
    
    Serial.print("Distance: ");
    Serial.print(cm);
    Serial.println(" cm");
    return cm;      
}

// دالة استقبال البلوتوث والتحكم بالاتجاهات
void HC05()
{
    if(Serial.available() > 0)      
    {
        serialData = Serial.read(); 
        
        // حصر الحروف لتجنب أي تداخل
        if(serialData == 'F' || serialData == 'B' || serialData == 'L' || 
           serialData == 'R' || serialData == 'S' || serialData == 'C' || serialData == 'D') 
        {
            cmd = serialData; 
        }
        
        // تعديل السرعة من التطبيق (+ أو -)
        if( serialData == '+' && Speed1 < 245) {
            Speed1 += 15; Speed2 = Speed1; Speed3 = Speed1; Speed4 = Speed1;
        }
        else if( serialData == '-' && Speed1 > 50) {
            Speed1 -= 15; Speed2 = Speed1; Speed3 = Speed1; Speed4 = Speed1;
        }
    }
    
    // تنفيذ الحركة بناءً على الأمر والمسافة حمايةً للسيارة
    if('F' == cmd)   
    {      
        if(distance > 20) {
            Motor(Forward, Speed1, Speed2, Speed3, Speed4); // تحرك للأمام إذا الطريق آمن [1]
        } else {
            Motor(Stop, 0, 0, 0, 0); // توقف تلقائياً فوراً إذا اقتربت من جدار لحماية السيارة [1]
            cmd = 'S'; // تحويل الحالة لتوقف
        }
    }
    else if('B' == cmd)     
    {   
        Motor(Back, Speed1, Speed2, Speed3, Speed4);
    }
    else if('L' == cmd)    
    {              
        Motor(Left, Speed1, Speed2, Speed3, Speed4); 
    }
    else if('R' == cmd)     
    {
        Motor(Right, Speed1, Speed2, Speed3, Speed4);         
    }
    else if('S' == cmd)      
    { 
        Motor(Stop, 0, 0, 0, 0); 
    }
    else if('C' == cmd)     
    {
        Motor(L_turn, Speed1, Speed2, Speed3, Speed4);         
    }
    else if('D' == cmd)     
    {
        Motor(R_turn, Speed1, Speed2, Speed3, Speed4);         
    }
}

// دالة إرسال النبضات للمحركات عبر درع L293D
void Motor(int Dir, int Spd1, int Spd2, int Spd3, int Spd4)
{
    analogWrite(PWM2A, Spd1); 
    analogWrite(PWM2B, Spd2); 
    analogWrite(PWM0A, Spd3); 
    analogWrite(PWM0B, Spd4); 
    
    digitalWrite(DIR_LATCH, LOW); 
    shiftOut(DATA, DIR_CLK, MSBFIRST, Dir);
    digitalWrite(DIR_LATCH, HIGH);
}
