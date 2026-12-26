// vis.html 用の図形とグラフの出力：-DVIS を付けてコンパイルしたときだけ vis.txt に書く
#pragma once
#include <bits/stdc++.h>

struct Vis
{
#ifdef VIS
    FILE *fp = nullptr;
    template <class... A> void put(const char *f, A... a)
    {
        if (!fp)
            fp = fopen("vis.txt", "w");
        fprintf(fp, f, a...);
    }
    void to(const std::string &path)
    {
        if (fp && fp != stderr)
            fclose(fp);
        fp = path.empty() ? stderr : fopen(path.c_str(), "w");
    }
    ~Vis()
    {
        if (fp && fp != stderr)
            fclose(fp);
    }
#else
    template <class... A> void put(const char *, A...) {}
    void to(const std::string &) {}
#endif
    void rect(double x, double y, double w, double h, const std::string &c = "") { put("rect %.10g %.10g %.10g %.10g %s\n", x, y, w, h, c.c_str()); }
    void box(double x, double y, double w, double h, const std::string &c = "") { put("box %.10g %.10g %.10g %.10g %s\n", x, y, w, h, c.c_str()); }
    void line(double x1, double y1, double x2, double y2, const std::string &c = "") { put("line %.10g %.10g %.10g %.10g %s\n", x1, y1, x2, y2, c.c_str()); }
    void arrow(double x1, double y1, double x2, double y2, const std::string &c = "") { put("arrow %.10g %.10g %.10g %.10g %s\n", x1, y1, x2, y2, c.c_str()); }
    void circle(double x, double y, double r, const std::string &c = "") { put("circle %.10g %.10g %.10g %s\n", x, y, r, c.c_str()); }
    void ring(double x, double y, double r, const std::string &c = "") { put("ring %.10g %.10g %.10g %s\n", x, y, r, c.c_str()); }
    void text(double x, double y, const std::string &s) { put("text %.10g %.10g %s\n", x, y, s.c_str()); }
    void cell(long long i, long long j, const std::string &c = "", const std::string &s = "") { put("cell %lld %lld %s %s\n", i, j, c.empty() && !s.empty() ? "white" : c.c_str(), s.c_str()); }
    void frame(const std::string &s = "") { put("frame %s\n", s.c_str()); }
    void keep() { put("keep%s\n", ""); }
    void plot(double x, double y, const std::string &name = "") { put("plot %.10g %.10g %s\n", x, y, name.c_str()); }
    static std::string heat(double v)
    {
        v = std::min(1.0, std::max(0.0, v));
        int r = (int)(255 * std::min(1.0, 2 * v)), b = (int)(255 * std::min(1.0, 2 - 2 * v));
        int g = (int)(255 * (1 - std::abs(2 * v - 1)) * 0.9 + 25);
        char buf[8];
        snprintf(buf, sizeof(buf), "#%02x%02x%02x", r, g, b);
        return buf;
    }
};
inline Vis vis;
