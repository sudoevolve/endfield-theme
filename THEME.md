# 写一个 aino 主题（`*-theme.hpp`）

这份文档面向想给 [aino](https://github.com/sudoevolve/aino) 写新主题、或者改现有主题的开发者。
完整的参考实现就是同目录的 [`endfield-theme.hpp`](endfield-theme.hpp)；本文按它的实际结构来讲。

## 1. 约定

| 项目 | 约定 |
| --- | --- |
| 文件名 | `<name>-theme.hpp`，例如 `solar-theme.hpp`、`endfield-theme.hpp` |
| 位置 | 与 `aino.hpp` 同目录，内部直接 `#include "aino.hpp"` |
| 命名空间 | `aino::<name>`，避免和 aino 自身符号冲突 |
| 必须暴露 | `theme(bool dark)`、`provider(bool dark)`、`apply(Window&, bool dark = false)` |
| 自动注册 | 文件末尾用静态变量调用 `aino::set_default_theme_provider(&provider)`，包含即生效 |
| 关闭自动注册 | 包含前定义 `<NAME>_THEME_NO_AUTO_INSTALL` |
| 依赖 | 带默认主题提供者的 `aino.hpp`（aino 0.5.8 + PR #10；本仓库附带的副本已包含） |
| 多主题共存 | 同时包含多个主题头时，**后包含的生效**（后执行的静态初始化覆盖前一个） |

主题头只负责“把颜色和度量填进 `aino::Theme`”以及（可选的）自己的扩展组件；
不要定义 `AINO_IMPLEMENTATION`，那是应用侧一个编译单元的事。

## 2. 最小可运行的主题包

把下面存成 `solar-theme.hpp`，与 `aino.hpp` 放在一起即可（已实测可编译运行）：

```cpp
// solar-theme.hpp —— 一个最小的 aino 主题包（与 aino.hpp 同目录）
#pragma once

#include "aino.hpp"

namespace solar {

/** 生成浅色或深色主题；只覆盖想改的字段，其余沿用内置值。 */
inline aino::Theme theme(bool dark) {
    using aino::Color;
    aino::Theme t = dark ? aino::Theme::dark() : aino::Theme::light();

    // 1) 表面：window_bg 的亮度同时决定 Theme::is_dark()
    t.window_bg      = dark ? Color::hex(0x10141A) : Color::hex(0xF6F7F9);
    t.control_bg     = dark ? Color::hex(0x1A2029) : Color::hex(0xFFFFFF);
    t.card_bg        = dark ? Color::hex(0x1A2029) : Color::hex(0xFFFFFF);
    t.sidebar_bg     = dark ? Color::hex(0x0C1015) : Color::hex(0xEDEFF3);
    t.title_bg       = t.window_bg;
    t.popover_bg     = t.control_bg;
    t.tooltip_bg     = dark ? Color::hex(0x2A3340) : Color::hex(0x1A2029);
    t.tooltip_stroke = dark ? Color::hex(0x3A4656) : Color::none();
    t.input_border   = dark ? Color::hex(0x3A4656) : Color::hex(0xC9D0DA);
    t.separator      = dark ? Color::hex(0x2A3340) : Color::hex(0xDDE2EA);

    // 2) 文字层级
    t.label  = dark ? Color::hex(0xF2F5F9) : Color::hex(0x161B22);
    t.label2 = dark ? Color::hex(0xB4BECC) : Color::hex(0x4B5563);
    t.label3 = dark ? Color::hex(0x8A95A6) : Color::hex(0x788291);
    t.label4 = dark ? Color::hex(0x5C6675) : Color::hex(0xA5AEBB);
    t.label5 = dark ? Color::hex(0x3D4654) : Color::hex(0xC6CDD7);

    // 3) 强调色：set_tint 会同步 tint_foreground / focus_ring / table_sel
    t.set_tint(Color::hex(0xFF8A00));
    t.tint_foreground = Color::hex(0x141414);   // 浅橙底上用深色字

    // 4) 控件填充与选中
    t.fill       = dark ? Color(255, 255, 255, 26) : Color(0, 0, 0, 22);
    t.fill2      = dark ? Color(255, 255, 255, 18) : Color(0, 0, 0, 14);
    t.fill3      = dark ? Color(255, 255, 255, 30) : Color(0, 0, 0, 10);
    t.fill4      = dark ? Color(255, 255, 255, 40) : Color(0, 0, 0, 28);
    t.fill5      = dark ? Color(255, 255, 255, 10) : Color(0, 0, 0, 8);
    t.fill_hover = dark ? Color(255, 255, 255, 44) : Color(0, 0, 0, 22);
    t.fill_press = dark ? Color(255, 255, 255, 60) : Color(0, 0, 0, 40);
    t.track      = t.fill3;
    t.table_sel_inactive = dark ? Color(255, 255, 255, 26) : Color(0, 0, 0, 18);
    t.row_alt    = dark ? Color(255, 255, 255, 10) : Color(0, 0, 0, 8);
    t.overlay    = Color(0, 0, 0, 128);
    t.shadow_color = dark ? Color(0, 0, 0, 150) : Color(0, 0, 0, 40);
    t.scrollbar  = t.label3.with_alpha(110);

    // 5) 度量：圆角、字号、内边距
    t.corner_smoothing = 0.6f;
    t.radius    = 10.0f;
    t.radius_sm = 6.0f;
    t.radius_lg = 14.0f;
    t.radius_xl = 16.0f;
    return t;
}

inline aino::Theme provider(bool dark) { return theme(dark); }
inline void apply(aino::Window& window, bool dark = false) { window.set_theme(theme(dark)); }

}  // namespace solar

// —— 包含即注册为默认主题；定义 SOLAR_THEME_NO_AUTO_INSTALL 可关闭自动注册 ——
#ifndef SOLAR_THEME_NO_AUTO_INSTALL
namespace solar {
namespace detail {
inline const bool auto_installed = [] {
    aino::set_default_theme_provider(&provider);
    return true;
}();
}  // namespace detail
}  // namespace solar
#endif
```

应用侧不需要改任何既有代码：

```cpp
#define AINO_IMPLEMENTATION
#include "solar-theme.hpp"   // 自动 include aino.hpp 并注册默认主题

int main() {
    aino::WindowConfig cfg;
    cfg.width = 960; cfg.height = 640;
    aino::Window window(cfg);          // 初始主题已经是 solar 亮色
    window.run([](aino::Ui& ui) {
        ui.clear(ui.theme().window_bg);
        // 原生 aino 组件照常写
    });
}
```

亮 / 暗切换：`solar::apply(window, true)` / `solar::apply(window, false)`。
如果窗口已经在用内置主题，也可以直接 `window.set_theme(solar::theme(true))`。

## 3. 机制

`Window` 构造时的主题选择逻辑只有一行：

```cpp
impl->theme = default_theme_provider() ? default_theme_provider()(false) : Theme::light();
```

- 默认主题提供者是一个全进程唯一的函数指针：`using DefaultThemeProvider = Theme (*)(bool dark);`，
  通过 `aino::set_default_theme_provider(&provider)` 注册，传 `nullptr` 恢复内置主题。
- `Window` 构造时以 `dark = false` 调用一次提供者作为**初始主题**；`WindowConfig` 没有明暗字段。
- 运行时切换明暗仍由 `window.set_theme(...)` / `apply(...)` 完成，**不会**再调用提供者。
- 每个窗口构造时各取一次当时的提供者；`Window` 之间互不影响。
- 主题只在 `Window` 初始化和 `set_theme()` 时进入 `Ui`；组件每帧读 `ui.theme()`。所以自绘代码要
  每帧从 `ui.theme()`（或自己的 `palette(ui.theme())`）取色，不要在初始化时缓存颜色，否则切换明暗后不会变。
- `Theme::same_as()` 会逐字段比较；每帧用“新建的相同主题”调用 `set_theme()` 不会触发重绘，
  但**值不同**时每帧调用会让窗口持续排帧、空闲 CPU 上升。只在真正切换时 `set_theme()`。

## 4. `Theme` 字段速查

`Theme` 定义在 `aino.hpp` 的 `struct Theme`，字段作者是 aino 上游；这里按用途列出写主题时实际要填的内容。
默认值见 aino 仓库 `docs/wiki/02-style-and-theme.md`。

### 4.1 强调色与文字

| 字段 | 作用 |
| --- | --- |
| `tint` | 主强调色。主按钮、开关打开态、进度、选中指示、焦点等强调部位取它 |
| `tint_foreground` | 强调色底上的文字色 |
| `focus_ring` | 键盘焦点环颜色（通常带透明度） |
| `label` | 主文字色 |
| `label2` | 次级说明文字 |
| `label3` | 弱提示文字（占位、辅助标记） |
| `label4` | 更弱的文字 / 禁用文字 |
| `label5` | 最弱一级的文字（极淡分隔标记） |

### 4.2 表面、面板与浮层

| 字段 | 作用 |
| --- | --- |
| `window_bg` | 窗口 / 页面底色；**`is_dark()` 由它的亮度判断**（`luminance() < 0.5` 即深色） |
| `control_bg` | 表格、浏览器、设置卡片等大块控件底 |
| `card_bg` | 分组卡片底 |
| `sidebar_bg` | 侧栏底 |
| `title_bg` | 标题栏区域底 |
| `popover_bg` | 弹出面板 / 菜单 / 对话框底 |
| `tooltip_bg` / `tooltip_stroke` | 悬停气泡底 / 描边 |
| `input_border` | 输入框描边 |
| `separator` | 分隔线 |
| `overlay` | 模态遮罩色（通常半透明黑） |
| `shadow_color` | 面板与浮层的投影色（一般带透明度） |
| `scrollbar` | 滚动条滑块色 |

### 4.3 交互填充、选中与轨道

| 字段 | 作用 |
| --- | --- |
| `fill` | 一级控件填充（标准按钮、中性块） |
| `fill2` `fill3` `fill4` `fill5` | 由重到轻的填充层级；悬停/选中/凹槽等在上面继续叠 |
| `fill_hover` / `fill_press` | 悬停 / 按下态覆盖色 |
| `track` | 滑杆、进度条等轨道色 |
| `table_sel` / `table_sel_inactive` | 表格选中行（窗口聚焦 / 失焦） |
| `row_alt` | 表格隔行底色 |

### 4.4 语义强调色板

`blue` `red` `orange` `yellow` `green` `mint` `teal` `cyan` `indigo` `purple` `pink` `brown` `gray`
以及 `red` 底上的文字 `on_red`。这些主要给应用和自绘组件取色，`Theme` 不会拿它们去改原生控件的语义；
把品牌的语义色（成功、警告、危险、信息……）映射到这里，应用写 `ui.theme().red` 就能跟着主题走。

### 4.5 度量

| 字段 | 默认 | 作用 |
| --- | --- | --- |
| `radius` | 6 | 标准控件圆角（按钮、输入框） |
| `radius_sm` | 4 | 小徽标 / 迷你控件圆角 |
| `radius_lg` | 10 | 面板 / 菜单 / 弹层圆角 |
| `radius_xl` | 12 | 分组卡片 / 表单大块圆角 |
| `radius_full` | 9999 | 胶囊形请求值，按几何尺寸算；原生开关 / 滑杆造型写死为胶囊 |
| `corner_smoothing` | 0.6 | 连续圆角强度 0..1；`0` 为纯圆弧（硬朗），`0.6` 为 macOS 连续圆角 |
| `font_size` | 13 | 默认正文字号 |
| `line_height` | 16 | 默认行高度量；实际行高以 `Ui::line_height()` 为准 |
| `pad_x` / `pad_y` | 16 / 4 | 默认水平 / 垂直内边距 |
| `size_h[5]` | 16/20/24/28/36 | Mini / Small / Medium / Large / XL 五档高度 |
| `size_radius[5]` | 4/5/6/7/9 | 五档圆角 |
| `size_font[5]` | 10/11/13/13/13 | 五档字号 |
| `size_line[5]` | 13/14/16/16/16 | 五档行高 |
| `size_padx[5]` | 7/10/16/16/16 | 五档水平内边距 |
| `size_pady[5]` | 2/3/4/6/10 | 五档垂直内边距 |

五档数组下标：`0 = Mini`、`1 = Small`、`2 = Medium`、`3 = Large`、`4 = XL`。
只改 `radius` 不改 `size_radius`，带尺寸档位的组件还会用旧圆角，风格会不一致。

### 4.6 字体

| 字段 | 作用 |
| --- | --- |
| `font_family` | 比例字体家族；空串 = 平台默认无衬线 |
| `font_family_mono` | 等宽字体家族；空串 = 平台默认等宽 |

`WindowConfig::font_family` / `font_family_mono` 非空时会覆盖主题里的同名字段；
`WindowConfig::font_path` 指定字体文件时进一步接管渲染字体。想让主题自带字体，直接填这两个字段即可。

### 4.7 成员函数

| 函数 | 作用 |
| --- | --- |
| `Theme::light()` / `Theme::dark()` | 内置完整主题；**新主题建议在这两者上覆盖**，未改的字段自动跟随上游 |
| `is_dark()` | `window_bg.luminance() < 0.5` |
| `track_well()` | 当前明暗对应的凹槽底色（浅色 8% 黑、深色 8% 白） |
| `set_tint(c)` | 设置 `tint` 并同步 `tint_foreground`、`focus_ring`、`table_sel` |
| `same_as(o)` | 逐字段比较，`set_theme()` 用它跳过重复设置 |

> 直接给 `t.tint` 赋值不会同步 `tint_foreground` / `focus_ring` / `table_sel`；
> 要么之后自己覆盖这三个字段，要么用 `set_tint()` 再改 `tint_foreground`。

## 5. 实践要点

下面几条来自 `endfield-theme.hpp` 的实现经验，写新主题时值得先看：

1. **从 `Theme::light()/dark()` 派生，不要从零构造 `Theme{}`。** 前者会带上上游新增的字段和默认字体；
   以后 aino 加字段，只覆盖自己关心的部分也不容易出空白/漏配。
2. **暗色主题必须让 `window_bg` 真的暗。** `is_dark()` 靠它的亮度判断，`track_well()`、`set_tint()` 的
   focus 透明度、以及很多第三方代码都依赖它；一个“深灰底但 `window_bg` 还是浅色”的主题会处处别扭。
3. **浅色强调色要单独检查对比度。** 当 `tint` 很亮（如 `#FFFA00` 信号黄）时：
   - aino 在包含 PR #11 后，`badge` 与默认变体按钮会自动把前景压深；更老的 `aino.hpp` 没有这个处理。
   - 自己写的按钮、标签、徽标要自己选前景（例如 `endfield::button` 的 Action 变体固定用 `on_action` 墨色）。
   - 如果要用 `set_tint()`，记得它按亮度自动选 `tint_foreground`，但阈值不一定符合你的设计，随后显式覆盖它。
4. **圆角与连续圆角决定“气质”。** `corner_smoothing = 0.6` 是 macOS 风格；`0` 加小半径
   （`radius = 4`、`radius_sm = 2`、`radius_lg = 4`）更硬、更工业。`radius_xl` 也要一起调。
5. **原生胶囊控件不能靠 `Theme` 改形状。** `ui.toggle` / `ui.slider` 等是写死的胶囊与圆钮；
   要换成方形、切角、竖条拨块，只能在主题头里自己画（见 `endfield::toggle` / `endfield::slider`），
   用 `ui.theme()` 的语义色取值以兼容明暗切换。
6. **`Theme` 装不下的东西放自己的色板。** 角色色、母题色、渐变档位等放到主题命名空间的
   `struct Palette`，提供 `palette(bool dark)` 和 `palette(const Theme& t)`（后者用 `t.is_dark()` 反查），
   自绘组件只依赖 `Palette`，原生组件继续用 `Theme`。参考 `endfield-theme.hpp` 的 `Palette` / `palette()`。
7. **动效按需请求帧。** 入场动画、跑马灯、闪烁用 `ui.tween` / `ui.tween_color` / `ui.request_animation_frame()`，
   只在变化时请求；静止时不要每帧请求动画帧，否则空闲 CPU 不会回零。
   一次性入场可用一张 `static std::unordered_map<uint64_t, float>` 记开始时间（见 `endfield::detail::intro()`）。
8. **主题头保持自包含。** `#pragma once` + `#include "aino.hpp"` + 标准库头；不引入全局可变状态，
   不假设包含顺序；自动注册块包在 `#ifndef <NAME>_THEME_NO_AUTO_INSTALL` 里方便测试与多主题共存。

## 6. 验证清单

写完主题后按这几项过一遍（`demo.cpp` 就是按这个思路做的全组件画廊）：

- [ ] 不调用任何 `apply` / `set_theme` 时，`Window` 初始即为新主题的亮色。
- [ ] `apply(win, true)` 切暗色、`apply(win, false)` 切回，`ui.theme().is_dark()` 与 `palette(ui.theme())` 同步变化。
- [ ] 原生组件逐个看：`button`（几种 variant）、`input` / `search_field`、`checkbox` / `toggle` / `slider` /
      `segmented` / `tabs`、`select`、`badge`、`alert`、`progress`、`table`、`menu`、`dialog`、`toast`、
      `tooltip`、`popover`、`scrollbar`。
- [ ] 文字对比度：`label`~`label4` 在 `window_bg` / `control_bg` / `popover_bg` 上都可读；浅色 `tint` 上的前景可读。
- [ ] 空闲 CPU：窗口静置时任务管理器显示 0%；只有交互或真正在播的动画才涨。
- [ ] 关闭自动注册（`#define <NAME>_THEME_NO_AUTO_INSTALL`）时程序仍能编译，初始主题回到内置；
      `set_default_theme_provider(nullptr)` 也能恢复内置主题。
- [ ] 包含两个主题头时，后包含的生效；只包含一个时不依赖包含顺序。

## 7. `endfield-theme.hpp` 结构导读

想照着写一个功能更全的主题，可以按这个顺序读参考实现：

| 文件内分段 | 内容 | 对应符号 |
| --- | --- | --- |
| 1 设计令牌 | 扩展色板与明暗两份色值 | `Palette`、`light_palette()`、`dark_palette()`、`palette()` |
| 2 `Theme` 映射 | 把色板与度量填进 `aino::Theme` | `theme(bool)`、`light()`、`dark()`、`provider()`、`apply()` |
| 3 常量 | 切角尺寸、动效时长 | `kCutSm/Md/Lg`、`kInstant/Fast/Base/Slow/Slower` |
| 4 母题图元 | 切角矩形、斜纹、角括号、取景角、刻度环、斜箭头、ghost text 等 | `fill_cut_rect`、`hatch`、`corner_brackets`、`tick_ring`、`diag_arrow` … |
| 5 动效 | 闪烁、跑马灯、不确定进度、一次性入场 | `flicker`、`marquee`、`loading_bar`、`detail::intro`、`reset_intro()` |
| 6 专属组件 | 按钮、开关、滑杆、标题、标签、物品格、数据 | `button`、`toggle`、`slider`、`bracket_title`、`section_title`、`tag`、`item_slot`、`stat` |
| 7 自动安装 | 包含即注册默认主题 | `detail::auto_installed` |

接口契约（`set_default_theme_provider` 的签名、调用时机、`<name>-theme.hpp` 约定）以上游文档为准：
aino 仓库 `docs/wiki/02-style-and-theme.md` 的 3.6 节与 `docs/wiki/17-theme-packages.md`（PR #10 合并后）。
