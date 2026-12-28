// Exercise real simulation frames and controls against a disposable save copy.
#define main gameEntry
#include "main.cpp"
#undef main
#include "widgets/egamewidget.h"
#include "widgets/eframedbutton.h"
#include "engine/ecampaign.h"
#include "fileIO/estreams.h"
#include "elanguage.h"
#include <cassert>
#include <iostream>
#include <climits>
int main(int argc,char** argv){
 assert(init());eGameDir::initialize();eNumbers::sLoad();
 eSettings settings;settings.fRes=eResolution(atoi(argv[1]),atoi(argv[2]));
 settings.fMediumTextures=settings.fLargeTextures=false;
 eMainWindow w;assert(w.initialize(settings));auto renderer=w.renderer();
 assert(eGameTextures::initialize(renderer));std::string t;
 while(!eGameTextures::loadNextMenu(settings,t)){}
 while(!eGameTextures::loadNextGame(settings,t)){}
 eSounds sounds;eMusic music;eLanguage::load();
 std::ifstream file("legacy.ez",std::ios::binary);assert(file);
 eReadStream src{eReadSource(&file)};src.readFormat();eGameWidgetSettings gs;gs.read(src);
 auto campaign=std::make_shared<eCampaign>();campaign->read(src);src.handlePostFuncs();
 w.showGame(campaign,gs);
 auto gw=dynamic_cast<eGameWidget*>(w.currentWidget());assert(gw);
 auto& board=campaign->parentCityBoard();
 std::function<eFramedButton*(eWidget*,std::string)> findButton=[&](eWidget* root,std::string name)->eFramedButton*{
  if(auto b=dynamic_cast<eFramedButton*>(root);b&&b->text()==name)return b;
  for(auto c:root->children())if(auto b=findButton(c,name))return b;
  return nullptr;
 };
 auto click=[&](std::string name){auto b=findButton(gw,name);assert(b);
  int x=b->width()/2,y=b->height()/2;
  for(eWidget* p=b;p;p=p->parent()){x+=p->x();y+=p->y();}
  assert(x>=0&&x<w.width()&&y>=0&&y<w.height());
  eMouseEvent e(x,y,false,false,eMouseButton::left,eMouseButton::left);
  assert(gw->mousePress(e));gw->mouseRelease(e);
 };
 auto key=[&](SDL_Scancode code){gw->keyPress({w.width()/2,w.height()/2,false,false,eMouseButton::none,code});};
 auto draw=[&](std::string path){SDL_RenderClear(renderer);ePainter p(renderer);gw->paint(p);
  auto surface=SDL_CreateRGBSurfaceWithFormat(0,w.width(),w.height(),32,SDL_PIXELFORMAT_ARGB8888);
  assert(!SDL_RenderReadPixels(renderer,nullptr,surface->format->format,surface->pixels,surface->pitch));
  assert(!IMG_SavePNG(surface,path.c_str()));SDL_FreeSurface(surface);
 };
 gs.fPaused=false;gs.fSpeedId=999;gs.fSpeed=10;gw->setSettings(gs);
 assert(gw->speedPreset()==0);
 const int rates[]={10,20,40};
 for(int i=0;i<3;i++){
  key(SDL_Scancode(SDL_SCANCODE_1+i));assert(gw->speedPreset()==i&&gw->settings().fSpeed==rates[i]);
  int before=board.totalTime();ePainter p(renderer);gw->paint(p);
  assert(board.totalTime()-before==rates[i]);
 }
 click("1 Normal");assert(gw->speedPreset()==0);
 click("2 Fast");assert(gw->speedPreset()==1);
 click("3 Faster");assert(gw->speedPreset()==2);
 assert(findButton(gw,"3 Faster")->fontColor()==eFontColor::yellow);
 for(const auto& name : {"1 Normal", "2 Fast", "3 Faster"}) {
  auto* b = findButton(gw,name); int tw, th; b->textureSize(tw,th);
  assert(tw <= b->width() && th <= b->height());
 }
 draw("speed-controls.png");
 key(SDL_SCANCODE_P);assert(gw->paused());click("2 Fast");assert(gw->paused()&&gw->speedPreset()==1);
 int before=board.totalTime();draw("speed-paused.png");assert(board.totalTime()==before);
 key(SDL_SCANCODE_P);assert(!gw->paused());key(SDL_SCANCODE_KP_3);assert(gw->speedPreset()==2);
 key(SDL_SCANCODE_LEFTBRACKET);assert(gw->speedPreset()==1);
 key(SDL_SCANCODE_RIGHTBRACKET);assert(gw->speedPreset()==2);
 char bytes[2048]={};eWriteStream dst{eWriteTarget(bytes)};dst.writeFormat("test");gw->settings().write(dst);
 eReadStream saved{eReadSource(bytes)};saved.readFormat();eGameWidgetSettings restored;restored.read(saved);
 click("1 Normal");gw->setSettings(restored);assert(gw->speedPreset()==2&&gw->settings().fSpeed==40);
 gs=gw->settings();gs.fSpeed=25;gs.fSpeedId=2;gw->setSettings(gs);assert(gw->speedPreset()==1);
 gs.fSpeed=INT_MIN;gw->setSettings(gs);assert(gw->speedPreset()==0);
 gs.fSpeed=100;gs.fSpeedId=5;gw->setSettings(gs);assert(gw->speedPreset()==2);
 std::cerr<<"Speed controls OK\n";std::_Exit(0);
}
