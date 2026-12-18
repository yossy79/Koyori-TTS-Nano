#include "../../mcu/esp32s3/examples/SerialEcho/main.cpp"
void test(std::string text,std::string expected,int samples){
 M5.Speaker.samples=0;Serial.tx.clear();Serial.rx=text+"\r\n";
 while(Serial.available())loop();
 assert(Serial.tx.find(expected)!=std::string::npos);
 assert(M5.Speaker.samples==samples);
}
int main(){
 setup();
 assert(Serial.tx.find("夢前黎")!=std::string::npos);
 test("/terms","OK terms",0);
 assert(Serial.tx.find("二次利用")!=std::string::npos);
 test("/info","OK Nano model=Tsukuyomi-chan",0);
 test("p こんにちは、オンセーゴーセーのデモです。","OK phones=33",0);
 test("今日は","ERR",0);
 test(std::string(1200,'a'),"ERR line too long",0);
 test("ESP32は3.3Vです。","OK phones=39",64896);
 M5.Speaker.fail=true;
 test("t Hello World!","ERR audio",0);
 M5.Speaker.fail=false;
 test("t Hello World!","OK phones=14",23040);
 test("t {あめが:2}ふる。","アメ↓ガ",19328);
 puts("SerialEcho mock PASS");
}
