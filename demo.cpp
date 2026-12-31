// ============================================================================
//  Endfield Theme Demo — 《明日方舟：终末地》主题库演示
//
//  这个文件只做两件关键的事：
//      1) #include "endfield-theme.hpp"（它内部 include aino.hpp 并自动把
//         aino 的默认主题换成终末地主题 —— 无需任何额外调用）
//      2) 用 endfield::theme / endfield::palette 取色，用 endfield:: 组件作画
//
//  编译：python build.py   （输出 EndfieldThemeDemo.exe）
// ============================================================================
#define AINO_IMPLEMENTATION
#include "endfield-theme.hpp"

#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

using namespace aino;
namespace ef = aino::endfield;

namespace {

/** @brief 字符串 → 稳定组件 ID（给动画、滚动区用）。 */
uint64_t H(const char* s) { return ef::detail::hash_id(s); }

/** @brief 演示用状态。 */
struct Demo {
    bool dark = false;
    bool check = true;
    bool sw = true;
    float slider = 0.42f;
    int tab = 0;
    int seg = 1;
    int item_sel = 2;
    std::string input = "ENDFIELD-08";
    std::string search;
    float flicker_start = -1.0f;   ///< 闪烁点亮动画的起始时刻（<0 表示尚未开始）
};

/** @brief 画一个终末地风格的面板（浅抬升底 + 1px 线 + 4px 圆角）。 */
void field_panel(Ui& ui, const Rect& r, const ef::Palette& p) {
    ui.panel(r, Style().background(p.surface_raised).stroke(1.0f, p.line).corner(4.0f));
}

/** @brief 一条带上下边线的跑马灯视窗。 */
void marquee_row(Ui& ui, const Rect& r, const std::string& text, const ef::Palette& p, float fs) {
    ui.fill_rect(Rect(r.x, r.y, r.w, 1.0f), p.line);
    ui.fill_rect(Rect(r.x, r.bottom() - 1.0f, r.w, 1.0f), p.line);
    ef::marquee(ui, r.inset(12.0f, 0.0f), text, fs, p.ink);
}

}  // namespace

int main() {
    WindowConfig cfg;
    cfg.width = 1180;
    cfg.height = 860;
    cfg.title = "ENDFIELD THEME · aino 0.5.8";
    cfg.resizable = false;
    cfg.center = true;
    cfg.anim_fps = 60.0f;

    Window window(cfg);
    if (!window.ok()) return 1;

    Demo d;

    window.run([&](Ui& ui) {
        // 主题色板：由当前 aino 主题反查（自动跟随亮 / 暗切换）
        const ef::Palette p = ef::palette(ui.theme());
        const float W = ui.width();
        const float Ht = ui.height();
        ui.clear(p.surface);

        // ====================================================================
        //  顶栏（固定，不随内容滚动）
        // ====================================================================
        const float header_h = 78.0f;
        ef::hazard_stripe(ui, Rect(0, 0, W, 4.0f), 4.0f);

        // 标题：[ 终末地 · 组件主题库 ]
        ef::bracket_title(ui, Rect(40, 18, 520, 40), "终末地 · 组件主题库", 30.0f, 1.0f);
        ef::tracked_text(ui, "ARKNIGHTS: ENDFIELD  //  UI THEME KIT FOR AINO 0.5.8",
                         Rect(42, 56, 560, 14), p.ink_tertiary, 10.0f, 600, 1.5f, Align::Left);

        // 右侧操作按钮：切换亮暗 + 重播入场
        if (ef::button(ui, H("hdr-theme"), d.dark ? "切换 亮色" : "切换 暗色",
                       Rect(W - 40 - 288, 22, 138, 40), ef::ButtonVariant::Action)) {
            d.dark = !d.dark;
            ef::apply(window, d.dark);
            ui.request_animation_frame();
        }
        if (ef::button(ui, H("hdr-replay"), "重播入场",
                       Rect(W - 40 - 138, 22, 138, 40), ef::ButtonVariant::Control)) {
            ef::reset_intro();
            d.flicker_start = ui.time();
            ui.request_animation_frame();
        }
        ef::registration_strip(ui, W - 40 - 78, 68, 3.0f, 26.0f);
        ui.fill_rect(Rect(0, header_h, W, 1.0f), p.line);

        // ====================================================================
        //  内容滚动区
        // ====================================================================
        const float pad = 40.0f;
        const float cw = W - pad * 2.0f - 10.0f;   // 右侧留 10px 给滚动条
        const Rect view(pad, header_h + 1.0f, cw, Ht - header_h - 1.0f);
        const float x = view.x;
        float cy = 26.0f;                           // 内容坐标系里的游标

        // 先建滚动作用域（内部自动裁剪 + 画滚动条）；A() 把内容坐标换算成屏幕坐标
        auto sc = ui.scroll(view, 2070.0f);
        auto A = [&](float lx, float ly, float w, float h) {
            return Rect(lx, view.y + ly - sc.offset, w, h);
        };

        // ---------------------------------------------------------------- S1 按钮
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-buttons"), A(x, y0, cw, 72), "BUTTONS", "按钮");
            const float b = y0 + 88.0f;
            // 第一排：五种语义变体
            ef::button(ui, H("b-action"), "执行操作", A(x, b, 150, 44), ef::ButtonVariant::Action);
            ef::button(ui, H("b-control"), "确认", A(x + 162, b, 150, 44), ef::ButtonVariant::Control);
            ef::button(ui, H("b-danger"), "删除", A(x + 324, b, 150, 44), ef::ButtonVariant::Danger);
            ef::button(ui, H("b-text"), "了解更多", A(x + 486, b, 150, 44), ef::ButtonVariant::Text);
            // 第二排左：Light 放在深色底上（它是为深色面准备的）
            const Rect strip = A(x, b + 58, 162, 52);
            ui.fill_rect(strip, p.surface_inverse);
            ef::button(ui, H("b-light"), "浅色按钮", strip.inset(6.0f, 6.0f), ef::ButtonVariant::Light);
            // 第二排中：禁用态
            ef::button(ui, H("b-dis-c"), "禁用", A(x + 174, b + 64, 110, 40), ef::ButtonVariant::Control, true);
            ef::button(ui, H("b-dis-a"), "禁用", A(x + 296, b + 64, 110, 40), ef::ButtonVariant::Action, true);
            // 第二排右：三档尺寸 S / M / L（26 / 40 / 56 里取 32 / 40 / 48 展示）
            ef::button(ui, H("b-s"), "S", A(x + 420, b + 68, 64, 32), ef::ButtonVariant::Control, false, 13.0f);
            ef::button(ui, H("b-m"), "M", A(x + 492, b + 64, 80, 40), ef::ButtonVariant::Control, false, 14.0f);
            ef::button(ui, H("b-l"), "L 48", A(x + 580, b + 60, 92, 48), ef::ButtonVariant::Control, false, 16.0f);

            // 右侧：原生 aino::Ui::button 六种变体（自动继承终末地主题映射）
            const Rect np = A(x + 696, y0 + 36, cw - 696, 150);
            field_panel(ui, np, p);
            ef::tracked_text(ui, "NATIVE AINO BUTTON", Rect(np.x + 14, np.y + 10, 240, 14),
                             p.ink_tertiary, 9.0f, 600, 1.3f, Align::Left);
            const float bw = 124.0f, bh = 34.0f;
            const float bx = np.x + 14.0f, by = np.y + 34.0f;
            ui.button("主要", Rect(bx, by, bw, bh));
            ui.button("标准", Rect(bx + bw + 8, by, bw, bh), Style().standard());
            ui.button("次要", Rect(bx + (bw + 8) * 2, by, bw, bh), Style().secondary());
            ui.button("描边", Rect(bx, by + bh + 10, bw, bh), Style().outline());
            ui.button("幽灵", Rect(bx + bw + 8, by + bh + 10, bw, bh), Style().ghost());
            ui.button("危险", Rect(bx + (bw + 8) * 2, by + bh + 10, bw, bh), Style().destructive());

            cy = y0 + 88.0f + 110.0f + 26.0f;
        }

        // ---------------------------------------------------------------- S2 标题与标记
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-titles"), A(x, y0, cw, 72), "TITLES & MARKERS", "标题与标记");
            const float b = y0 + 88.0f;

            // 左：面板里的方括号标题 + 系列标签
            const Rect lp = A(x, b, 540, 176);
            field_panel(ui, lp, p);
            ef::bracket_title(ui, Rect(lp.x + 20, lp.y + 16, 360, 46), "灰烬协议", 32.0f);
            ui.fill_rect(Rect(lp.x + 20, lp.y + 72, lp.w - 40, 1.0f), p.line);
            ef::bracket_title(ui, Rect(lp.x + 20, lp.y + 82, 260, 30), "终末地工业", 20.0f);
            ef::tracked_text(ui, "OPERATOR  //  PROFILE 08", Rect(lp.x + 20, lp.y + 114, 320, 14),
                             p.ink_tertiary, 9.5f, 600, 1.4f, Align::Left);
            float tx = lp.x + 20.0f;
            ef::tag(ui, Rect(tx, lp.y + 140, 50, 22), "NEW", p.action, p.on_action, ef::kCutSm);
            tx += 58.0f;
            ef::tag(ui, Rect(tx, lp.y + 140, 62, 22), "行动中", p.control, p.on_control, 0.0f);
            tx += 70.0f;
            ef::tag(ui, Rect(tx, lp.y + 140, 50, 22), "限时", p.alert_fill, Color::white(), 0.0f);
            tx += 58.0f;
            ef::tag(ui, Rect(tx, lp.y + 140, 62, 22), "已同步", p.confirm, p.on_action, 0.0f);

            // 右：ghost text + 取景角 + 警示条
            const Rect rp = A(x + 556, b, cw - 556, 176);
            ui.fill_rect(rp, p.surface_raised);
            ui.stroke_rect(rp.inset(0.5f), p.line, 4.0f, 1.0f);
            ui.push_clip(rp);
            ef::grid(ui, rp, p.ink.with_alpha(10), 22.0f);
            ef::ghost_text(ui, "ENDFIELD", rp, p.ink.with_alpha(18), 86.0f, Align::Right);
            const Rect vf = Rect(rp.x + 176, rp.y + 40, 190, 92);
            ef::viewfinder(ui, vf, p.ink, 22.0f, 1.5f, false);
            ef::tracked_text(ui, "◆ SAMPLE // 0x08", Rect(vf.x, vf.cy() - 9.0f, vf.w, 18),
                             p.ink, 12.0f, 600, 1.6f, Align::Center);
            ui.pop_clip();
            ef::hazard_stripe(ui, Rect(rp.x, rp.bottom() - 10.0f, rp.w, 10.0f), 10.0f);

            cy = y0 + 88.0f + 176.0f + 26.0f;
        }

        // ---------------------------------------------------------------- S3 物品格与详情
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-items"), A(x, y0, cw, 72), "ITEMS & DETAIL", "物品格与详情");
            const float b = y0 + 88.0f;

            struct SlotDef { int rarity; int count; bool is_new; const char* glyph; };
            const SlotDef defs[6] = {
                {1, 24, false, "◆"}, {2, 3, true, "▲"}, {3, 12, false, "■"},
                {4, 1, false, ""},   {4, 0, true, "●"},  {2, 6, false, "▲"},
            };
            for (int i = 0; i < 6; ++i) {
                ef::ItemSlot it;
                it.rarity = defs[i].rarity;
                it.count = defs[i].count;
                it.is_new = defs[i].is_new;
                it.glyph = defs[i].glyph;
                it.selected = (d.item_sel == i);
                if (ef::item_slot(ui, H("slot-0") + uint64_t(i) * 977u, A(x + i * 108.0f, b, 96, 96), it)) {
                    d.item_sel = i;
                }
            }

            // 右：详情面板（刻度环 + NO.08 / 10 + 稀有度菱形）
            const Rect dp = A(x + 660, b, cw - 660, 176);
            field_panel(ui, dp, p);
            const float rcx = dp.x + 82.0f, rcy = dp.y + 92.0f;
            ef::tick_ring(ui, rcx, rcy, 58.0f, 48, 0.06f, 0.56f, p.line, p.action, 8.0f, 1.4f, 4);
            Style ns;
            ns.font_size = 28.0f; ns.font_weight = 700; ns.align = Align::Center; ns.valign = VAlign::Middle;
            ui.draw_text("82", Rect(rcx - 40, rcy - 22, 80, 32), p.ink, ns);
            ef::tracked_text(ui, "LOAD", Rect(rcx - 40, rcy + 8, 80, 14), p.ink_tertiary, 9.0f, 600, 1.4f, Align::Center);

            const float tx = dp.x + 160.0f;
            ef::tracked_text(ui, "ITEM DETAIL  //  02", Rect(tx, dp.y + 16, 240, 14), p.ink_tertiary, 9.5f, 600, 1.3f, Align::Left);
            Style ts;
            ts.font_size = 22.0f; ts.font_weight = 700; ts.align = Align::Left; ts.valign = VAlign::Middle;
            ui.draw_text("协议核心", Rect(tx, dp.y + 34, 240, 30), p.ink, ts);
            ef::tracked_text(ui, "NO.08 / 10", Rect(tx, dp.y + 68, 160, 16), p.ink_secondary, 12.0f, 500, 1.2f, Align::Left);
            for (int i = 0; i < 4; ++i)
                ef::diamond(ui, tx + 8.0f + i * 16.0f, dp.y + 104.0f, 4.5f, i < 3 ? p.rarity[2] : p.line);
            ef::progress_bar(ui, Rect(tx, dp.y + 124, 220, 6), 0.72f, p.action, p.line);
            ef::tracked_text(ui, "SYNC RATE 72%", Rect(tx, dp.y + 136, 220, 14), p.ink_tertiary, 9.0f, 600, 1.2f, Align::Left);

            cy = y0 + 88.0f + 176.0f + 26.0f;
        }

        // ---------------------------------------------------------------- S4 数据与反馈
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-data"), A(x, y0, cw, 72), "DATA & FEEDBACK", "数据与反馈");
            const float b = y0 + 88.0f;

            ef::stat(ui, A(x, b, 150, 86), "128.4K", "累计产量", &p.data, "OUTPUT");
            ef::stat(ui, A(x + 170, b, 150, 86), "92%", "同步率", &p.action, "SYNC");
            ef::stat(ui, A(x + 340, b, 150, 86), "06", "在线设备", &p.confirm, "DEVICES");
            ef::stat(ui, A(x + 510, b, 150, 86), "3.2s", "平均响应", &p.notice, "LATENCY");

            ef::progress_bar(ui, A(x, b + 106, 320, 8), 0.72f, p.action, p.line);
            ef::progress_bar(ui, A(x, b + 124, 320, 8), 0.34f, p.data, p.line);
            ef::progress_bar(ui, A(x, b + 142, 320, 8), 0.12f, p.alert, p.line);
            ef::loading_bar(ui, A(x, b + 164, 320, 6), 0.0f, true, nullptr, nullptr);

            // 右：原生 sparkline / bars 面板
            const Rect sp = A(x + 660, b, cw - 660, 176);
            field_panel(ui, sp, p);
            ef::tracked_text(ui, "OUTPUT  //  24H", Rect(sp.x + 16, sp.y + 10, 200, 14), p.ink_tertiary, 9.5f, 600, 1.3f, Align::Left);
            const std::vector<float> line_v = {12, 18, 15, 24, 21, 30, 27, 36, 33, 41, 38, 46, 44, 52};
            const std::vector<float> bar_v  = {8, 14, 11, 19, 16, 24, 20, 28, 22, 30};
            ui.sparkline(line_v, Rect(sp.x + 16, sp.y + 32, sp.w - 32, 62), Style().background(p.data));
            ui.bars(bar_v, Rect(sp.x + 16, sp.y + 106, sp.w - 32, 54), Style().background(p.action).corner(0.0f));

            cy = y0 + 88.0f + 176.0f + 26.0f;
        }

        // ---------------------------------------------------------------- S5 动效
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-motion"), A(x, y0, cw, 72), "MOTION", "动效");
            const float b = y0 + 88.0f;

            marquee_row(ui, A(x, b, cw, 36),
                        "// 工程日志：协议核心已就绪 —— 检测到异常信号 —— 请前往 O.M.V. 帝江号甲板集合 —— "
                        "ENDFIELD INDUSTRIES  //  SIGNAL 0x08  //  工程日志：协议核心已就绪",
                        p, 15.0f);

            // 闪烁点亮：三次短促闪烁后亮起（0.6s），由“重播入场”重新触发
            if (d.flicker_start < 0.0f) d.flicker_start = ui.time();
            const float ft = (ui.time() - d.flicker_start) / 0.60f;
            const float fa = ef::flicker(ft);
            if (ft < 1.0f) ui.request_animation_frame();
            ef::fill_cut_rect(ui, A(x, b + 56, 22, 22), ef::detail::alpha(p.action, fa), ef::kCutSm);
            ef::tracked_text(ui, "SIGNAL LOCK", A(x + 32, b + 56, 170, 22), ef::detail::alpha(p.ink, fa), 12.0f, 700, 1.6f, Align::Left);

            // 斜箭头：从 -48° 到 0° 的旋转刻度（静态展示四个角度）
            const float arrow_y = view.y + b + 67.0f - sc.offset;
            for (int i = 0; i < 4; ++i)
                ef::diag_arrow(ui, x + 260.0f + i * 54.0f, arrow_y, 16.0f, p.ink, -48.0f + 16.0f * i, 2.4f);

            // 跑马灯说明
            Style hs;
            hs.font_size = 12.0f; hs.align = Align::Right; hs.valign = VAlign::Middle;
            ui.draw_text("点击右上角「重播入场」重看闪烁与分节标题", A(x + cw - 460, b + 56, 460, 22), p.ink_secondary, hs);

            cy = y0 + 88.0f + 78.0f + 26.0f;
        }

        // ---------------------------------------------------------------- S6 母题
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-motifs"), A(x, y0, cw, 72), "MOTIFS", "母题");
            const float b = y0 + 88.0f;
            const float tw = 262.0f, th = 176.0f, tg = 14.0f;
            auto tile = [&](int i) { return A(x + i * (tw + tg), b, tw, th); };
            auto tile_label = [&](const Rect& r, const char* latin, const char* zh) {
                ef::tracked_text(ui, latin, Rect(r.x + 12, r.y + 140, 140, 14), p.ink_tertiary, 9.0f, 600, 1.3f, Align::Left);
                Style s; s.font_size = 13.0f; s.font_weight = 600; s.align = Align::Left; s.valign = VAlign::Middle;
                ui.draw_text(zh, Rect(r.x + 12, r.y + 153, 200, 18), p.ink, s);
            };

            // 1 斜纹
            {
                const Rect r = tile(0);
                ui.fill_rect(r, p.surface_raised);
                ui.stroke_rect(r.inset(0.5f), p.line, 4.0f, 1.0f);
                const Rect in = Rect(r.x + 16, r.y + 16, r.w - 32, 108);
                ui.fill_rect(in, p.surface_sunken);
                ef::hatch(ui, in, p.ink.with_alpha(34), 1.9f, 6.0f);
                ef::fill_cut_rect(ui, Rect(in.x + in.w - 66, in.y + 10, 56, 26), p.action, ef::kCutSm);
                ef::tracked_text(ui, "HATCH", Rect(in.x + in.w - 66, in.y + 10, 56, 26), p.on_action, 9.0f, 700, 1.2f, Align::Center);
                tile_label(r, "HATCH  /  45°", "斜纹质感");
            }
            // 2 切角
            {
                const Rect r = tile(1);
                ui.fill_rect(r, p.surface_raised);
                ui.stroke_rect(r.inset(0.5f), p.line, 4.0f, 1.0f);
                const Rect in = Rect(r.x + 1, r.y + 1, r.w - 2, 138);
                ui.fill_rect(in, p.surface_inverse);
                ef::fill_cut_rect(ui, Rect(in.x + 16, in.y + 18, 96, 44), p.action, 10.0f, ef::Cut::TopRight);
                ef::fill_cut_rect(ui, Rect(in.x + 124, in.y + 18, 108, 44), p.control, 10.0f, ef::Cut::BothRight);
                ef::fill_cut_rect(ui, Rect(in.x + 16, in.y + 76, 124, 44), Color::hex(0xF2F2F2), 10.0f, ef::Cut::Diagonal);
                Style s; s.font_size = 12.0f; s.font_weight = 700; s.align = Align::Center; s.valign = VAlign::Middle;
                ui.draw_text("ACTION", Rect(in.x + 16, in.y + 18, 90, 44), p.on_action, s);
                ui.draw_text("CONTROL", Rect(in.x + 124, in.y + 18, 104, 44), p.on_control, s);
                ui.draw_text("LIGHT", Rect(in.x + 16, in.y + 76, 118, 44), Color::hex(0x191919), s);
                tile_label(r, "CUT  /  45°", "切角");
            }
            // 3 警示条 + 角括号
            {
                const Rect r = tile(2);
                ui.fill_rect(r, p.surface_raised);
                ui.stroke_rect(r.inset(0.5f), p.line, 4.0f, 1.0f);
                ef::hazard_stripe(ui, Rect(r.x + 1, r.y + 1, r.w - 2, 12), 12.0f);
                const Rect tgt = Rect(r.x + 34, r.y + 42, r.w - 68, 76);
                ef::corner_brackets(ui, tgt, p.ink, 14.0f, 2.0f, 4.0f, 1.0f);
                ef::tracked_text(ui, "TARGET  //  04", Rect(tgt.x, tgt.cy() - 9.0f, tgt.w, 18), p.ink, 11.0f, 600, 1.4f, Align::Center);
                tile_label(r, "HAZARD  /  BRACKETS", "警示条与角括号");
            }
            // 4 网格与点阵
            {
                const Rect r = tile(3);
                ui.fill_rect(r, p.surface_raised);
                ui.stroke_rect(r.inset(0.5f), p.line, 4.0f, 1.0f);
                const Rect in = Rect(r.x + 1, r.y + 1, r.w - 2, 138);
                ui.fill_rect(in, p.surface_sunken);
                ef::grid(ui, in, p.ink.with_alpha(24), 16.0f);
                ef::dot_grid(ui, Rect(in.x + 14, in.y + 14, 112, 56), p.ink.with_alpha(110), 6.0f, 1.5f);
                ef::fill_cut_rect(ui, Rect(in.x + 150, in.y + 62, 78, 42), p.action, 8.0f, ef::Cut::TopRight);
                tile_label(r, "GRID  /  DOTS", "测绘网格");
            }

            cy = y0 + 88.0f + 176.0f + 26.0f;
        }

        // ---------------------------------------------------------------- S7 原生组件
        {
            const float y0 = cy;
            ef::section_title(ui, H("sec-native"), A(x, y0, cw, 72), "NATIVE CONTROLS", "原生组件（自动继承主题）");
            const float b = y0 + 88.0f;
            const Rect np = A(x, b, cw, 300);
            field_panel(ui, np, p);

            const float lx = np.x + 24.0f;
            const float rx = np.x + 560.0f;

            ef::tracked_text(ui, "INPUT  //  输入", A(lx, b + 14, 240, 14), p.ink_tertiary, 9.5f, 600, 1.3f, Align::Left);
            ui.input(&d.input, A(lx, b + 34, 360, 40));
            ui.search_field(&d.search, A(lx, b + 86, 360, 40), Style().hint("搜索协议、设备或日志").corner(4.0f));
            ui.checkbox(&d.check, "启用同步", A(lx, b + 142, 220, 24));
            // 开关与滑杆用主题库的终末地造型版本（方形轨道 / 方形拨块），原生版是胶囊造型
            ef::toggle(ui, H("native-sw"), &d.sw, A(lx, b + 178, 50, 26));
            ef::slider(ui, H("native-sl"), &d.slider, 0.0f, 1.0f, A(lx + 72, b + 176, 288, 30));
            ui.tabs({"概览", "日志", "设置"}, &d.tab, A(lx, b + 224, 360, 40));

            ef::tracked_text(ui, "SEGMENTED  //  分段", A(rx, b + 14, 240, 14), p.ink_tertiary, 9.5f, 600, 1.3f, Align::Left);
            ui.segmented({"日常", "行动", "档案"}, &d.seg, A(rx, b + 34, 360, 38));
            ui.badge("NEW", A(rx, b + 88, 56, 22));
            ui.badge("BETA", A(rx + 64, b + 88, 56, 22));
            ui.kbd("Ctrl + K", A(rx + 136, b + 88, 86, 22));
            ui.kbd("Esc", A(rx + 230, b + 88, 54, 22));
            ui.alert("协议警告", "检测到未授权的终端接入请求，请核实来源。", A(rx, b + 122, 500, 64));
            ui.progress(0.64f, A(rx, b + 208, 300, 10));
            ui.progress_ring(0.72f, A(rx + 320, b + 200, 34, 34));
            ui.spinner(A(rx + 370, b + 200, 32, 32));
            ui.skeleton(A(rx + 414, b + 204, 86, 24), Style().animate());

            cy = y0 + 88.0f + 300.0f + 26.0f;
        }

        // ---------------------------------------------------------------- 页脚
        {
            ef::registration_strip(ui, view.x + cw * 0.5f - 39.0f, view.y + cy + 6.0f - sc.offset, 4.0f, 26.0f);
            ef::tracked_text(ui, "END  //  AINO 0.5.8  ·  ENDFIELD THEME", A(view.x, cy + 18, cw, 14),
                             p.ink_tertiary, 9.5f, 600, 1.6f, Align::Center);
            cy += 50.0f;
        }
    });
    return 0;
}
