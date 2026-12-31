# endfield-theme.hpp

《明日方舟：终末地》工业编辑风主题库，给 [aino](https://github.com/sudoevolve/aino) 0.5.8 用：纸白 / 烟黑的底、墨色的字、一处 `#FFFA00` 信号黄，外加切角、角括号、取景角、刻度环、斜纹、警示条、分节标题等母题与组件。

![亮色主题](screenshots/light-1-overview.png)

## 用法

把 `endfield-theme.hpp` 和本仓库的 `aino.hpp` 放进你的 aino 项目，然后**只包含它** —— 默认主题会自动换成终末地主题，现有代码一行都不用改：

```cpp
#define AINO_IMPLEMENTATION
#include "endfield-theme.hpp"      // 自动 include 同目录的 aino.hpp，并注册默认主题

int main() {
    aino::WindowConfig cfg;
    cfg.width = 1180; cfg.height = 860;
    aino::Window window(cfg);      // 已经是终末地亮色主题
    window.run([](aino::Ui& ui) {
        const auto p = aino::endfield::palette(ui.theme());
        ui.clear(p.surface);
        // 原生 aino 组件照常写：ui.button / ui.input / ui.tabs / ui.alert ...
        // 也可以直接用 endfield:: 里的专属组件与母题
    });
}
```

- **亮 / 暗切换**：`endfield::apply(window, dark)`；色板用 `endfield::palette(ui.theme())` 取。
- **主题文件约定**：主题统一命名 `<name>-theme.hpp`，放在 `aino.hpp` 同目录。主题头在包含时调用 `aino::set_default_theme_provider()` 注册自己；同时包含多个时后包含的生效。不包含任何主题头时，`aino.hpp` 的行为与官方 0.5.8 完全一致。
- **对 aino.hpp 的改动**：仅 3 处（见 `patches/aino-0.5.8-theme-hooks.diff`），已作为上游 PR 提交：[sudoevolve/aino#10](https://github.com/sudoevolve/aino/pull/10)（默认主题提供者）、[sudoevolve/aino#11](https://github.com/sudoevolve/aino/pull/11)（浅色强调色文字对比度）。合并后可直接换用官方 `aino.hpp`；在此之前请使用本仓库随附的副本。
- **写新主题**：看 [`THEME.md`](THEME.md) —— 主题包约定、最小可编译模板、`Theme` 字段速查、实践要点与验证清单。

## 内容

| 类别 | 内容 |
| --- | --- |
| 主题映射 | `endfield::theme(dark)`：语义色板、信号黄强调、圆角 4 / 2、`corner_smoothing = 0`、五档尺寸；原生 aino 组件（button / input / tabs / badge / alert / progress / segmented …）自动换皮 |
| 专属组件 | `button`（Action / Control / Light / Text / Danger）、`toggle`、`slider`、`bracket_title`、`section_title`、`tag`、`item_slot`、`stat`、`marquee`、`loading_bar`、`flicker` |
| 母题 | 切角 `fill_cut_rect` / `stroke_cut_rect`、角括号 `corner_brackets`、取景角 `viewfinder`、刻度环 `tick_ring`、斜纹 `hatch`、警示条 `hazard_stripe`、点阵 `dot_grid`、网格 `grid`、注册色条 `registration_strip`、斜箭头 `diag_arrow`、`ghost_text`、`tracked_text`、`diamond` / `hexagon` |
| 动效 | 时长常量 `kInstant / kFast / kBase / kSlow / kSlower`、闪烁点亮 `flicker`、一次性入场 `intro` / `reset_intro` |

> 原生 aino 的开关、滑杆是胶囊造型；终末地造型请用 `endfield::toggle` / `endfield::slider`（方形轨道 + 切角 / 方形竖条拨块）。

## 演示

`python build.py` 编译 `demo.cpp` → `EndfieldThemeDemo.exe`（`demo.cpp` 除了 `#include "endfield-theme.hpp"` 之外就是普通 aino 代码；右上角可切换亮暗、重播入场动画）。

| 亮色 | 暗色 |
| --- | --- |
| ![](screenshots/light-1-overview.png) | ![](screenshots/dark-1-overview.png) |
| ![](screenshots/light-2-data-motion.png) | ![](screenshots/dark-2-data-motion.png) |
| ![](screenshots/light-3-native.png) | ![](screenshots/dark-3-native.png) |

## 说明

- 设计语言参考 [icaruszezen/endfield-ui](https://github.com/icaruszezen/endfield-ui)（MIT，非官方爱好者项目），色值与尺寸取自其公开的令牌与规范；本仓库为原创 C++ 实现，不包含任何官方素材、字体或代码。
- 非官方项目，与鹰角网络 / GRYPHLINE 没有任何关联。

## 许可

MIT，见 `LICENSE`。`aino.hpp` 来自 [sudoevolve/aino](https://github.com/sudoevolve/aino)（Apache-2.0，见 `third_party/aino-LICENSE-Apache-2.0.txt`）。
