// SPDX-License-Identifier: AGPL-3.0-or-later
// Draws the repository's link card (1280x640) and README banner (1280x400) as SVG, then renders
// each to PNG: cargo run --release --bin make-images -- <folder>, run in src/assets.
use render::{FONT, Renderer};
use std::{env, error::Error, fs, path::Path};

const NAME: &str = "ffxiii-ps3-purist";
const CHIPS: [&str; 4] = ["720p at 30 FPS", "PS3 start logo", "Quit Game row", "No launcher"];

fn waves(w: f64, h: f64) -> String {
    let n = 7;
    let mut paths = Vec::new();
    for i in 0..n {
        let fi = i as f64;
        let y = h * (0.42 + fi * 0.055);
        let a = h * (0.10 + fi * 0.012);
        let d = format!(
            "M -50 {y:.0} C {:.0} {:.0}, {:.0} {:.0}, {:.0} {:.0} S {:.0} {:.0}, {:.0} {y:.0}",
            w * 0.25,
            y - a,
            w * 0.45,
            y + a,
            w * 0.7,
            y - a * 0.4,
            w + 50.0,
            y + a * 0.6,
            w + 80.0
        );
        let op = 0.05 + 0.025 * (n - i) as f64;
        paths.push(format!(
            r##"<path d="{d}" fill="none" stroke="#9cc4ff" stroke-opacity="{op:.2}" stroke-width="{:.1}"/>"##,
            1.6 + fi * 0.4
        ));
    }
    paths.join("\n")
}

// A menu of four lines, the last one picked.
fn menu(x: f64, y: f64, s: f64) -> String {
    let mut parts = Vec::new();
    for (i, width) in [96.0, 108.0, 90.0, 104.0].into_iter().enumerate() {
        let (left, top) = (x + 14.0 * s * i as f64, y + 44.0 * s * i as f64);
        let picked = i == 3;
        let (fill, opacity) = if picked { ("#ffffff", 1.0) } else { ("#9cc4ff", 0.45) };
        parts.push(format!(
            r##"<rect x="{left:.0}" y="{top:.0}" width="{:.0}" height="{:.0}" rx="{:.0}" fill="{fill}" fill-opacity="{opacity}"/>"##,
            width * s, 13.0 * s, 6.5 * s
        ));
        if picked {
            let (tip, middle) = (left - 14.0 * s, top + 6.5 * s);
            parts.push(format!(
                r##"<path d="M {tip:.0} {middle:.0} L {:.0} {:.0} L {:.0} {:.0} Z" fill="#3d8bff"/>"##,
                tip - 22.0 * s, middle - 13.0 * s, tip - 22.0 * s, middle + 13.0 * s
            ));
        }
    }
    parts.join("\n")
}

fn chips(x: f64, y: f64, size: f64) -> String {
    let (mut parts, mut cx) = (Vec::new(), x);
    for c in CHIPS {
        let w = c.len() as f64 * size * 0.56 + size * 1.4;
        parts.push(format!(
            r##"<rect x="{cx:.0}" y="{y:.0}" width="{w:.0}" height="{:.0}" rx="{:.0}" fill="#ffffff" fill-opacity="0.07" stroke="#9cc4ff" stroke-opacity="0.35"/>"##,
            size * 1.9, size * 0.95
        ));
        parts.push(format!(
            r##"<text x="{:.0}" y="{:.0}" font-family="{FONT}" font-size="{size:.0}" fill="#d6e2f5" text-anchor="middle">{c}</text>"##,
            cx + w / 2.0, y + size * 1.28
        ));
        cx += w + size * 0.8;
    }
    parts.join("\n")
}

struct Card {
    h: f64,
    title_size: f64,
    sub_size: f64,
    chip_size: f64,
    tx: f64,
    ty: f64,
    menu: (f64, f64, f64),
    lines: &'static [&'static str],
}

fn card(c: &Card) -> String {
    let (w, h, tx, ty, sub_size, title_size) = (1280.0, c.h, c.tx, c.ty, c.sub_size, c.title_size);
    let lines: String = c.lines.iter().enumerate().map(|(i, l)| format!(
        r##"<text x="{}" y="{:.0}" font-family="{FONT}" font-size="{sub_size}" fill="#c3d3ea">{l}</text>"##,
        tx + 3.0, ty + sub_size * (1.7 + 1.45 * i as f64)
    )).collect();
    let chip_y = ty + sub_size * (1.7 + 1.45 * c.lines.len() as f64) + c.chip_size * 0.6;
    format!(
        r##"<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">
<defs><linearGradient id="bg" x1="0" y1="0" x2="1" y2="1">
<stop offset="0" stop-color="#07101f"/><stop offset="0.6" stop-color="#0c1d3d"/><stop offset="1" stop-color="#123a73"/>
</linearGradient></defs>
<rect width="{w}" height="{h}" fill="url(#bg)"/>
{}
{}
<text x="{tx}" y="{ty}" font-family="{FONT}" font-weight="700" font-size="{title_size}" fill="#ffffff">{NAME}</text>
{lines}
{}
</svg>
"##,
        waves(w, h),
        menu(c.menu.0, c.menu.1, c.menu.2),
        chips(tx, chip_y, c.chip_size)
    )
}

fn main() -> Result<(), Box<dyn Error>> {
    let out = env::args().nth(1).ok_or("usage: make-images <folder>")?;
    let renderer = Renderer::default();
    let social = Card {
        h: 640.0,
        title_size: 78.0,
        sub_size: 34.0,
        chip_size: 24.0,
        tx: 80.0,
        ty: 280.0,
        menu: (1000.0, 215.0, 1.2),
        lines: &["Final Fantasy XIII on Linux the PS3 way"],
    };
    let banner = Card {
        h: 400.0,
        title_size: 64.0,
        sub_size: 27.0,
        chip_size: 21.0,
        tx: 70.0,
        ty: 165.0,
        menu: (1010.0, 125.0, 1.05),
        lines: &["Final Fantasy XIII on Linux the PS3 way"],
    };
    for (name, svg, zoom) in [
        ("social-preview", card(&social), 1.0),
        ("readme-banner", card(&banner), 2.0),
    ] {
        let out = Path::new(&out);
        fs::write(out.join(format!("{name}.svg")), &svg)?;
        renderer
            .render(&svg, zoom)
            .save_png(out.join(format!("{name}.png")))?;
    }
    Ok(())
}
