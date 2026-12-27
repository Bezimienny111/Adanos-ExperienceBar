// SPDX-License-Identifier: MPL-2.0
#pragma once

#include "Hud.h"

namespace adanos::experience {
struct LevelRange {
    int start,goal;
    double fraction(int xp) const { return double(xp-start)/(goal-start); }
};

inline std::optional<LevelRange> range(HeroProgress hero) {
    // At level 2930 the next threshold no longer fits the game's signed int.
    if (hero.level<0 || hero.level>2929 || hero.points<0) return {};
    int64_t level=hero.level;
    int64_t start=250*level*(level+1);
    int64_t goal=250*(level+1)*(level+2);
    if (goal>INT32_MAX || hero.xp<start || hero.xp>=goal) return {};
    return LevelRange{int(start),int(goal)};
}

inline std::wstring number(int value) {
    auto text=std::to_wstring(value);
    for (auto i=text.size();i>3;i-=3) text.insert(i-3,L" ");
    return text;
}

inline std::wstring caption(const Options& options,HeroProgress hero,LevelRange level,bool perLevel) {
    std::wstring text;
    auto append=[&](const std::wstring& part) {
        if (!text.empty()) text+=L"    ·    ";
        text+=part;
    };
    if (options[XpLevel]) append(tr(L"Poziom ",L"Level ")+number(hero.level));
    if (options[XpPoints]) append(tr(L"PN ",L"LP ")+number(hero.points));
    if (options[XpNumbers]) {
        const int base=perLevel ? level.start : 0;
        append(L"XP "+number(hero.xp-base)+L" / "+number(level.goal-base));
    }
    return text;
}

inline void meter(Gdiplus::Graphics& g,int width,int height,double fraction) {
    using namespace Gdiplus;
    const int mid=height/2;
    // Bevelled metal rim and a recessed, softly lit channel.
    auto band=[&](int inset,ARGB top,ARGB bottom) {
        const int tip=mid-inset, right=width-1-inset, base=height-1-inset;
        Point edge[]{{inset,mid},{inset+tip,inset},{right-tip,inset},
                     {right,mid},{right-tip,base},{inset+tip,base}};
        LinearGradientBrush brush(Point(0,inset),Point(0,base+1),Color(top),Color(bottom));
        g.FillPolygon(&brush,edge,6);
    };
    int rim=std::max(1,height/10);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    band(0,0xff302825,0xff100c10);
    band(rim,0xffffedc4,0xff665442);
    band(2*rim,0xff100e15,0xff3d3341);
    const int x=mid+1,y=3*rim,w=width-2*x,h=height-2*y;
    const int fill=std::clamp(int(w*fraction),0,w);
    if (fill>0) {
        LinearGradientBrush purple(Point(0,y),Point(0,y+h),Color(0xffd49aff),Color(0xff481079));
        Color colors[]{Color(0xffe6bfff),Color(0xffac55ef),Color(0xff7926bc),Color(0xff45166f)};
        REAL stops[]{0,.25f,.6f,1};
        purple.SetInterpolationColors(colors,stops,4);
        g.FillRectangle(&purple,x,y,fill,h);
    }
    for (int end:{mid/2,width-1-mid/2}) {
        SolidBrush gold(Color(0xffebd8ad));
        g.FillEllipse(&gold,end-rim,mid-rim,2*rim,2*rim);
    }
}

inline RECT draw(Gdiplus::Graphics& g,const Options& options,HeroProgress hero,unsigned length=100,bool perLevel=false) {
    using namespace Gdiplus;
    auto level=range(hero);
    Rect view;
    if (!level || !options.showExperience() || g.GetVisibleClipBounds(&view)!=Ok ||
        view.Width<320 || view.Height<180) return {};
    const auto text=caption(options,hero,*level,perLevel);
    float scale=std::min(view.Width/1024.f,view.Height/768.f);
    int base=std::min(view.Width,std::max(310,int(536*scale)));
    int line=text.empty() ? 0 : std::max(21,int(18*scale));
    int bar=options[XpBar] ? std::max(12,int(12*scale)) : 0;
    int barWidth=bar ? std::min(view.Width,MulDiv(base,length,100)) : 0;
    // Keep the text at its normal size even when the bar is shorter.
    int width=std::max(barWidth,line ? base : 0);
    int height=line+bar+4;
    int dx=view.Width-width,dy=view.Height-height;
    int x=options[XpCustom] ? MulDiv(dx,options[XpX],100) : dx/2;
    int y=options[XpCustom] ? MulDiv(dy,options[XpY],100) : std::max(0,dy-int(85*scale));
    g.TranslateTransform(float(x),float(y));
    g.SetClip(Rect(0,0,width,height));
    if (bar) {
        auto state=g.Save();
        g.TranslateTransform(float((width-barWidth)/2+2),float(line+2));
        meter(g,barWidth-4,bar,level->fraction(hero.xp));
        g.Restore(state);
    }
    if (line) {
        StringFormat format;
        format.SetAlignment(StringAlignmentCenter);
        format.SetLineAlignment(StringAlignmentCenter);
        format.SetFormatFlags(StringFormatFlagsNoWrap);
        REAL size=std::max(13.f,12.f*scale);
        Font font(L"Georgia",size,FontStyleBold,UnitPixel);
        RectF bounds;
        g.MeasureString(text.c_str(),-1,&font,PointF(),&bounds);
        float fit=std::min(1.f,(width-6.f)/std::max(1.f,bounds.Width));
        g.TranslateTransform(width*.5f,2.f+line*.5f);
        g.ScaleTransform(fit,fit);
        SolidBrush shade(Color(230,12,6,16)),ink(Color(255,255,239,205));
        for (auto p:{PointF(-1,0),PointF(1,0),PointF(0,-1),PointF(0,1),PointF(1,2)})
            g.DrawString(text.c_str(),-1,&font,p,&format,&shade);
        g.DrawString(text.c_str(),-1,&font,PointF(),&format,&ink);
    }
    return {x,y,x+width,y+height};
}
} // namespace adanos::experience
