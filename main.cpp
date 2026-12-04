\
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ctime>
#include <string>
#include <cstdio>
int screen=0;
bool use24Hour=true;
bool alarmEnabled=false;
bool alarmRinging=false;
bool stopwatchRunning=false;
bool timerRunning=false;
int alarmHour=7;
int alarmMinute=0;
int lastAlarmDay=-1;
int timerSetSeconds=300;
int timerRemaining=300;
int selectedMonth=0;
int selectedYear=0;
double stopwatchElapsed=0;
sf::Clock stopwatchClock;
sf::Clock timerClock;
sf::Font font;
sf::Color background(15,20,35);
sf::Color panel(28,37,58);
sf::Color accent(70,160,255);
sf::Color white(240,245,255);
sf::Color muted(155,170,195);
sf::Color green(70,210,145);
sf::Color red(245,85,100);
void drawText(sf::RenderWindow& window,const std::string& value,unsigned int size,float x,float y,sf::Color color=white){
sf::Text text(font,value,size);
text.setFillColor(color);
text.setPosition(sf::Vector2f(x,y));
window.draw(text);
}
void drawButton(sf::RenderWindow& window,const std::string& value,float x,float y,float w,float h,sf::Color color=accent){
sf::RectangleShape button(sf::Vector2f(w,h));
button.setPosition(sf::Vector2f(x,y));
button.setFillColor(color);
window.draw(button);
sf::Text text(font,value,19);
text.setFillColor(white);
sf::FloatRect bounds=text.getLocalBounds();
text.setPosition(sf::Vector2f(x+(w-bounds.size.x)/2-bounds.position.x,y+(h-bounds.size.y)/2-bounds.position.y-2));
window.draw(text);
}
bool inside(float x,float y,float w,float h,sf::Vector2i mouse){
return mouse.x>=x&&mouse.x<=x+w&&mouse.y>=y&&mouse.y<=y+h;
}
int daysInMonth(int month,int year){
int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
if(month==1&&((year%400==0)||(year%4==0&&year%100!=0)))return 29;
return days[month];
}
std::string monthName(int month){
const char* names[]={"January","February","March","April","May","June","July","August","September","October","November","December"};
return names[month];
}
void drawHeader(sf::RenderWindow& window,const std::string& heading){
drawText(window,"DIGITAL CLOCK",30,35,25,accent);
drawText(window,heading,22,40,95,white);
drawButton(window,"HOME",850,30,110,45,panel);
}
void drawMenu(sf::RenderWindow& window){
drawText(window,"DIGITAL CLOCK",48,250,75,accent);
drawText(window,"Your personal time management application",18,280,145,muted);
drawButton(window,"LIVE CLOCK",300,220,400,60,accent);
drawButton(window,"ALARM",300,300,400,60,panel);
drawButton(window,"STOPWATCH",300,380,400,60,panel);
drawButton(window,"COUNTDOWN TIMER",300,460,400,60,panel);
drawButton(window,"CALENDAR",300,540,400,60,panel);
drawText(window,"Select an option to continue",16,365,630,muted);
}
void drawClockScreen(sf::RenderWindow& window,const std::tm& now){
char timeBuffer[30];
char dateBuffer[80];
int hour=now.tm_hour;
if(!use24Hour){
hour%=12;
if(hour==0)hour=12;
}
if(use24Hour)std::snprintf(timeBuffer,sizeof(timeBuffer),"%02d:%02d:%02d",hour,now.tm_min,now.tm_sec);
else std::snprintf(timeBuffer,sizeof(timeBuffer),"%02d:%02d:%02d %s",hour,now.tm_min,now.tm_sec,now.tm_hour>=12?"PM":"AM");
std::snprintf(dateBuffer,sizeof(dateBuffer),"%s, %d %s %d",now.tm_wday==0?"Sunday":now.tm_wday==1?"Monday":now.tm_wday==2?"Tuesday":now.tm_wday==3?"Wednesday":now.tm_wday==4?"Thursday":now.tm_wday==5?"Friday":"Saturday",now.tm_mday,monthName(now.tm_mon).c_str(),now.tm_year+1900);
drawHeader(window,"LIVE CLOCK");
sf::Text timeText(font,timeBuffer,76);
timeText.setFillColor(accent);
sf::FloatRect bounds=timeText.getLocalBounds();
timeText.setPosition(sf::Vector2f((1000-bounds.size.x)/2,250));
window.draw(timeText);
sf::Text dateText(font,dateBuffer,25);
dateText.setFillColor(white);
sf::FloatRect dateBounds=dateText.getLocalBounds();
dateText.setPosition(sf::Vector2f((1000-dateBounds.size.x)/2,370));
window.draw(dateText);
drawButton(window,use24Hour?"SWITCH TO 12 HOUR":"SWITCH TO 24 HOUR",350,480,300,55,panel);
}
void drawAlarm(sf::RenderWindow& window){
drawHeader(window,"ALARM");
char alarmText[30];
std::snprintf(alarmText,sizeof(alarmText),"%02d:%02d",alarmHour,alarmMinute);
drawText(window,"ALARM TIME",20,410,200,muted);
sf::Text timeText(font,alarmText,70);
timeText.setFillColor(alarmEnabled?green:accent);
sf::FloatRect bounds=timeText.getLocalBounds();
timeText.setPosition(sf::Vector2f((1000-bounds.size.x)/2,245));
window.draw(timeText);
drawButton(window,"HOUR -",250,365,120,50,panel);
drawButton(window,"HOUR +",630,365,120,50,panel);
drawButton(window,"MINUTE -",250,430,120,50,panel);
drawButton(window,"MINUTE +",630,430,120,50,panel);
drawButton(window,alarmEnabled?"DISABLE ALARM":"ENABLE ALARM",350,510,300,55,alarmEnabled?red:green);
if(alarmRinging){
sf::RectangleShape alert(sf::Vector2f(420,65));
alert.setPosition(sf::Vector2f(290,590));
alert.setFillColor(red);
window.draw(alert);
drawText(window,"ALARM RINGING!",25,390,605,white);
}
}
void drawStopwatch(sf::RenderWindow& window){
drawHeader(window,"STOPWATCH");
double total=stopwatchElapsed;
if(stopwatchRunning)total+=stopwatchClock.getElapsedTime().asSeconds();
int minutes=static_cast<int>(total)/60;
int seconds=static_cast<int>(total)%60;
int hundredths=static_cast<int>((total-static_cast<int>(total))*100);
char buffer[40];
std::snprintf(buffer,sizeof(buffer),"%02d:%02d:%02d",minutes,seconds,hundredths);
sf::Text timeText(font,buffer,75);
timeText.setFillColor(accent);
sf::FloatRect bounds=timeText.getLocalBounds();
timeText.setPosition(sf::Vector2f((1000-bounds.size.x)/2,260));
window.draw(timeText);
drawButton(window,stopwatchRunning?"PAUSE":"START / RESUME",230,410,230,60,stopwatchRunning?red:green);
drawButton(window,"RESET",540,410,230,60,panel);
drawText(window,stopwatchRunning?"STOPWATCH RUNNING":"STOPWATCH PAUSED",18,390,510,muted);
}
void drawTimer(sf::RenderWindow& window){
drawHeader(window,"COUNTDOWN TIMER");
int minutes=timerRemaining/60;
int seconds=timerRemaining%60;
char buffer[30];
std::snprintf(buffer,sizeof(buffer),"%02d:%02d",minutes,seconds);
sf::Text timeText(font,buffer,85);
timeText.setFillColor(timerRemaining==0?red:accent);
sf::FloatRect bounds=timeText.getLocalBounds();
timeText.setPosition(sf::Vector2f((1000-bounds.size.x)/2,240));
window.draw(timeText);
drawButton(window,"- 1 MIN",220,365,150,55,panel);
drawButton(window,"+ 1 MIN",630,365,150,55,panel);
drawButton(window,timerRunning?"PAUSE":"START / RESUME",230,465,230,60,timerRunning?red:green);
drawButton(window,"RESET",540,465,230,60,panel);
if(timerRemaining==0)drawText(window,"TIME IS UP!",28,410,570,red);
}
void drawCalendar(sf::RenderWindow& window,const std::tm& now){
drawHeader(window,"CALENDAR");
int month=now.tm_mon;
int year=now.tm_year+1900;
drawText(window,monthName(month)+" "+std::to_string(year),32,385,160,accent);
const char* weekdays[]={"SUN","MON","TUE","WED","THU","FRI","SAT"};
for(int i=0;i<7;i++)drawText(window,weekdays[i],17,180+i*95,235,muted);
std::tm first={};
first.tm_mday=1;
first.tm_mon=month;
first.tm_year=year-1900;
first.tm_isdst=-1;
std::mktime(&first);
int start=first.tm_wday;
int count=daysInMonth(month,year);
for(int day=1;day<=count;day++){
int position=start+day-1;
int row=position/7;
int col=position%7;
float x=175+col*95;
float y=280+row*55;
if(day==now.tm_mday){
sf::CircleShape circle(19);
circle.setPosition(sf::Vector2f(x+4,y-2));
circle.setFillColor(accent);
window.draw(circle);
drawText(window,std::to_string(day),18,x+13,y+3,white);
}else{
drawText(window,std::to_string(day),18,x+13,y+3,white);
}
}
drawText(window,"Today's date is highlighted",15,390,625,muted);
}
int main(){
if(!font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")){
std::cout<<"Font not found. Install it using: sudo apt install fonts-dejavu-core\n";
return 1;
}
sf::RenderWindow window(sf::VideoMode({1000,700}),"Digital Clock");
window.setFramerateLimit(60);
std::time_t currentTime=std::time(nullptr);
std::tm currentDate=*std::localtime(&currentTime);
selectedMonth=currentDate.tm_mon;
selectedYear=currentDate.tm_year+1900;
while(window.isOpen()){
bool mouseClicked=false;
sf::Vector2i mousePosition=sf::Mouse::getPosition(window);
while(const std::optional<sf::Event> event=window.pollEvent()){
if(event->is<sf::Event::Closed>())window.close();
if(const auto* key=event->getIf<sf::Event::KeyPressed>()){
if(key->code==sf::Keyboard::Key::Escape)screen=0;
if(screen==1&&key->code==sf::Keyboard::Key::Space)use24Hour=!use24Hour;
if(screen==2&&key->code==sf::Keyboard::Key::Up)alarmHour=(alarmHour+1)%24;
if(screen==2&&key->code==sf::Keyboard::Key::Down)alarmHour=(alarmHour+23)%24;
if(screen==2&&key->code==sf::Keyboard::Key::Right)alarmMinute=(alarmMinute+1)%60;
if(screen==2&&key->code==sf::Keyboard::Key::Left)alarmMinute=(alarmMinute+59)%60;
if(screen==3&&key->code==sf::Keyboard::Key::Space){
if(stopwatchRunning){
stopwatchElapsed+=stopwatchClock.getElapsedTime().asSeconds();
stopwatchRunning=false;
}else{
stopwatchClock.restart();
stopwatchRunning=true;
}
}
if(screen==4&&key->code==sf::Keyboard::Key::Space){
if(timerRunning){
timerRemaining-=static_cast<int>(timerClock.getElapsedTime().asSeconds());
if(timerRemaining<0)timerRemaining=0;
timerRunning=false;
}else if(timerRemaining>0){
timerClock.restart();
timerRunning=true;
}
}
}
if(event->is<sf::Event::MouseButtonPressed>())mouseClicked=true;
}
currentTime=std::time(nullptr);
currentDate=*std::localtime(&currentTime);
if(alarmEnabled&&!alarmRinging&&currentDate.tm_hour==alarmHour&&currentDate.tm_min==alarmMinute&&currentDate.tm_mday!=lastAlarmDay){
alarmRinging=true;
lastAlarmDay=currentDate.tm_mday;
}
if(timerRunning){
int elapsed=static_cast<int>(timerClock.getElapsedTime().asSeconds());
if(elapsed>0){
timerRemaining-=elapsed;
if(timerRemaining<=0){
timerRemaining=0;
timerRunning=false;
}
timerClock.restart();
}
}
if(mouseClicked){
if(screen==0){
if(inside(300,220,400,60,mousePosition))screen=1;
else if(inside(300,300,400,60,mousePosition))screen=2;
else if(inside(300,380,400,60,mousePosition))screen=3;
else if(inside(300,460,400,60,mousePosition))screen=4;
else if(inside(300,540,400,60,mousePosition))screen=5;
}else if(inside(850,30,110,45,mousePosition)){
screen=0;
}else if(screen==1){
if(inside(350,480,300,55,mousePosition))use24Hour=!use24Hour;
}else if(screen==2){
if(inside(250,365,120,50,mousePosition))alarmHour=(alarmHour+23)%24;
if(inside(630,365,120,50,mousePosition))alarmHour=(alarmHour+1)%24;
if(inside(250,430,120,50,mousePosition))alarmMinute=(alarmMinute+59)%60;
if(inside(630,430,120,50,mousePosition))alarmMinute=(alarmMinute+1)%60;
if(inside(350,510,300,55,mousePosition)){
alarmEnabled=!alarmEnabled;
alarmRinging=false;
}
if(alarmRinging&&inside(290,590,420,65,mousePosition))alarmRinging=false;
}else if(screen==3){
if(inside(230,410,230,60,mousePosition)){
if(stopwatchRunning){
stopwatchElapsed+=stopwatchClock.getElapsedTime().asSeconds();
stopwatchRunning=false;
}else{
stopwatchClock.restart();
stopwatchRunning=true;
}
}
if(inside(540,410,230,60,mousePosition)){
stopwatchElapsed=0;
stopwatchRunning=false;
}
}else if(screen==4){
if(inside(220,365,150,55,mousePosition)&&!timerRunning){
timerSetSeconds-=60;
if(timerSetSeconds<60)timerSetSeconds=60;
timerRemaining=timerSetSeconds;
}
if(inside(630,365,150,55,mousePosition)&&!timerRunning){
timerSetSeconds+=60;
timerRemaining=timerSetSeconds;
}
if(inside(230,465,230,60,mousePosition)){
if(timerRunning){
timerRemaining-=static_cast<int>(timerClock.getElapsedTime().asSeconds());
if(timerRemaining<0)timerRemaining=0;
timerRunning=false;
}else if(timerRemaining>0){
timerClock.restart();
timerRunning=true;
}
}
if(inside(540,465,230,60,mousePosition)){
timerRunning=false;
timerRemaining=timerSetSeconds;
}
}
}
window.clear(background);
if(screen==0)drawMenu(window);
else if(screen==1)drawClockScreen(window,currentDate);
else if(screen==2)drawAlarm(window);
else if(screen==3)drawStopwatch(window);
else if(screen==4)drawTimer(window);
else if(screen==5)drawCalendar(window,currentDate);
window.display();
}
return 0;
}

