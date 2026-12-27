// SPDX-License-Identifier: MPL-2.0
#include "ExperienceBar.h"
#include <cassert>
#include <cstdio>

using namespace adanos;
using namespace adanos::experience;

static void checkDrawing() {
    Options opts(L"");
    opts.loadExperience(std::filesystem::absolute(L"../ExperienceBar.ini").c_str());
    const HeroProgress hero{6250,4,7};
    auto label=[&](HeroProgress stats,bool perLevel) {
        return caption(opts,stats,range(stats).value(),perLevel);
    };
    englishUI=true;
    assert(label(hero,false)==L"Level 4    ·    LP 7    ·    XP 6 250 / 7 500");
    englishUI=false;
    assert(label(hero,false)==L"Poziom 4    ·    PN 7    ·    XP 6 250 / 7 500");
    assert(label(hero,true)==L"Poziom 4    ·    PN 7    ·    XP 1 250 / 2 500");
    assert(label({0,0,0},true).ends_with(L"XP 0 / 500"));
    assert(label({500,1,10},true).ends_with(L"XP 0 / 1 000"));
    assert(label({750,1,10},true).ends_with(L"XP 250 / 1 000"));
    assert(label({750,1,10},false).ends_with(L"XP 750 / 1 500"));
    assert(label({1501,2,20},true).ends_with(L"XP 1 / 1 500"));
    assert(label({7500,5,17},true).ends_with(L"XP 0 / 3 000"));
    puts("XP total and per-level captions, exact thresholds and carryover OK");
    for (unsigned percent:{25u,100u,200u}) {
        Gdiplus::Bitmap layer(1024,768,PixelFormat32bppPARGB);
        RECT area;
        {
            Gdiplus::Graphics g(&layer);
            area=draw(g,opts,hero,percent);
        }
        assert(area.left>=0 && area.right<=1024 && area.left+area.right==1024);
        const int half=std::min(1024,MulDiv(536,percent,100))/2;
        Gdiplus::Color inside,outside;
        layer.GetPixel(512-half+12,area.bottom-8,&inside);
        layer.GetPixel(512-half,area.bottom-8,&outside);
        assert(inside.GetA()>0 && outside.GetA()==0);
    }
    for (auto [width,height]:{std::pair{1280,720},{1920,1080},{2560,1440},{3440,1440}}) {
        Gdiplus::Bitmap layer(width,height,PixelFormat32bppPARGB);
        RECT area;
        {
            Gdiplus::Graphics g(&layer);
            area=draw(g,opts,hero);
        }
        assert(std::abs(area.left+area.right-width)<=1 && area.bottom<height);
        Gdiplus::Color left,right;
        int y=area.bottom-2-std::max(12,int(12*(height/768.f)))/2;
        layer.GetPixel(width/2-50,y,&left);
        layer.GetPixel(width/2+50,y,&right);
        assert(left.GetB()>left.GetG()+50 && right.GetB()<100);
        if (width==2560) {
            assert(std::abs(area.bottom-1278)<6);
            const CLSID png={0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
            const Gdiplus::Rect bounds(area.left,area.top,area.right-area.left,area.bottom-area.top);
            std::unique_ptr<Gdiplus::Bitmap> crop(layer.Clone(bounds,PixelFormat32bppARGB));
            assert(crop && crop->Save(L"ExperienceBar.png",&png)==Gdiplus::Ok);
        }
    }
    opts.xp[XpCustom-XpEnabled]=1;
    opts.xp[XpX-XpEnabled]=opts.xp[XpY-XpEnabled]=100;
    for (int mask=0;mask<16;++mask) {
        for (int i=0;i<4;++i) opts.xp[1+i]=(mask>>i)&1;
        Gdiplus::Bitmap layer(800,600,PixelFormat32bppPARGB);
        Gdiplus::Graphics g(&layer);
        auto area=draw(g,opts,hero,25);
        assert(mask ? area.right==800 && area.bottom==600 : IsRectEmpty(&area));
        if (mask==1) assert(area.right-area.left==MulDiv(418,25,100));
    }
}

int main() {
    assert(range({0,0,0})->goal==500);
    assert(range({6250,4,7})->fraction(6250)==.5);
    assert(range({7499,4,0})->goal==7500);
    assert(range({7500,5,17})->fraction(7500)==0);
    assert(range({7501,5,17})->goal==10500);
    assert(!range({7500,4,7}) && !range({4999,4,0}) && !range({1,-1,0}));
    assert(!range({0,INT32_MAX,0}) && !range({1,0,-1}));
    ULONG_PTR token{};
    Gdiplus::GdiplusStartupInput input;
    assert(Gdiplus::GdiplusStartup(&token,&input,nullptr)==Gdiplus::Ok);
    checkDrawing();
    Gdiplus::GdiplusShutdown(token);
    puts("XP thresholds, all display combinations, edge positioning and rendering OK");
}
