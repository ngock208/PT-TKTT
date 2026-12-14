
let duLieu = [];
let thongKe = [];
let bieuDo = {};

const thuatToan = [
    "Brute Force", "Held-Karp", "Branch and Bound",
    "Nearest Neighbor", "2-Opt"
];

const mau = [
    "#2563eb", "#16a34a", "#dc2626",
    "#9333ea", "#ea580c"
];

const $ = id => document.getElementById(id);

// 1. Doc du lieu da do san
async function taiDuLieuSan() {
    try {
        const res = await fetch("data/raw_results_off.csv", {
            cache: "no-store"
        });

        if (!res.ok) throw new Error("Không tìm thấy CSV.");

        docCSV(await res.text());
    } catch (e) {
        $("thongBao").textContent = "Lỗi: " + e.message;
    }
}

// Doc CSV moi
$("fileCSV").onchange = async function () {
    if (!this.files.length) return;

    try {
        const file = this.files[0];
        docCSV(await file.text());

        $("thongBao").textContent =
            "Đang sử dụng: " + file.name +
            " | Số lượt đo: " + duLieu.length;
    } catch (e) {
        $("thongBao").textContent = "Lỗi: " + e.message;
    }
};

// 2. Doc va kiem tra CSV
function docCSV(text) {
    const dong = text.trim().split(/\r?\n/);
    const cot = dong[0].replace(/^\uFEFF/, "").split(",");

    const batBuoc = [
        "algorithm", "type", "n", "file", "run", "status",
        "time_ms", "operations", "cost",
        "optimal_cost", "gap_percent"
    ];

    if (!batBuoc.every(c => cot.includes(c)))
        throw new Error("Sai định dạng CSV.");

    const moi = dong.slice(1).filter(d => d.trim()).map(d => {
        const a = d.split(",");
        const obj = {};

        if (a.length !== cot.length)
            throw new Error("Sai số lượng cột.");

        cot.forEach((c, i) => obj[c] = a[i].trim());

        for (const c of batBuoc.slice(6).concat(["n", "run"])) {
            obj[c] = obj[c] === "" ? null : Number(obj[c]);

            if (obj[c] !== null && !Number.isFinite(obj[c]))
                throw new Error("Số liệu không hợp lệ.");
        }

        if (!thuatToan.includes(obj.algorithm) ||
            !["random", "uniform", "hard_bnb"].includes(obj.type) ||
            !["SUCCESS", "TIMEOUT", "ERROR"].includes(obj.status) ||
            !Number.isInteger(obj.n) || obj.n < 2 ||
            !Number.isInteger(obj.run) || obj.run < 1)
            throw new Error("Thông tin lượt đo không hợp lệ.");

        if (obj.status === "SUCCESS" &&
            [obj.time_ms, obj.operations, obj.cost]
                .some(x => !Number.isFinite(x) || x < 0))
            throw new Error("Thiếu hoặc sai số liệu SUCCESS.");

        return obj;
    });

    if (!moi.length) throw new Error("CSV không có dữ liệu.");

    duLieu = moi;
    tinhThongKe();

    $("soThuatToan").textContent =
        new Set(duLieu.map(d => d.algorithm)).size;

    $("soLuotDo").textContent = duLieu.length;

    $("soKichThuoc").textContent =
        new Set(duLieu.map(d => d.n)).size;

    $("soThanhCong").textContent =
        duLieu.filter(d => d.status === "SUCCESS").length;

    $("thongBao").textContent =
        `Đã đọc thành công ${duLieu.length} lượt đo.`;

    capNhat();
}

// 3. Trung binh va do lech chuan mau
function trungBinh(a) {
    return a.length
        ? a.reduce((s, x) => s + x, 0) / a.length
        : null;
}

function doLechChuan(a) {
    if (a.length < 2) return null;

    const tb = trungBinh(a);
    const tong = a.reduce((s, x) => s + (x - tb) ** 2, 0);

    return Math.sqrt(tong / (a.length - 1));
}

// 4. Phan nhom va tinh thong ke
function tinhThongKe() {
    const nhom = {};

    for (const d of duLieu) {
        const key = `${d.algorithm}|${d.type}|${d.n}`;

        if (!nhom[key]) nhom[key] = [];
        nhom[key].push(d);
    }

    thongKe = Object.values(nhom).map(a => {
        const ok = a.filter(d => d.status === "SUCCESS");

        const laySo = cot =>
            ok.map(d => d[cot]).filter(Number.isFinite);

        const time = laySo("time_ms");
        const ops = laySo("operations");
        const gap = laySo("gap_percent");

        return {
            algorithm: a[0].algorithm,
            type: a[0].type,
            n: a[0].n,
            success: ok.length,
            timeout: a.filter(d => d.status === "TIMEOUT").length,
            error: a.filter(d => d.status === "ERROR").length,
            mean_time_ms: trungBinh(time),
            std_time_ms: doLechChuan(time),
            mean_operations: trungBinh(ops),
            std_operations: doLechChuan(ops),
            mean_gap_percent: trungBinh(gap),
            std_gap_percent: doLechChuan(gap)
        };
    });

    thongKe.sort((a, b) =>
        thuatToan.indexOf(a.algorithm) -
        thuatToan.indexOf(b.algorithm) ||
        a.type.localeCompare(b.type) || a.n - b.n
    );
}

// 5. Ham do phuc tap ly thuyet
function giaiThua(n) {
    let kq = 1;
    for (let i = 2; i <= n; i++) kq *= i;
    return kq;
}

function lyThuyet(ten, n, cot) {
    const ops = cot === "mean_operations";

    switch (ten) {
        case "Brute Force":
            return giaiThua(n);

        case "Held-Karp":
            return ops
                ? 2 * (n - 1) + (n - 1) * (n - 2) * 2 ** (n - 3)
                : n * n * 2 ** n;

        case "Branch and Bound":
            return n * n * giaiThua(n);

        case "Nearest Neighbor":
            return ops ? n * (n - 1) / 2 : n * n;

        case "2-Opt":
            return ops ? Math.max(0, n * (n - 3) / 2) : n * n;
    }
}

// 6. Tao mot duong bieu do
function taoDuong(ten, a, cot, color, netDut = false) {
    return {
        label: ten,
        data: a.map(d => ({ x: d.n, y: d[cot] })),
        borderColor: color,
        backgroundColor: color,
        borderDash: netDut ? [6, 4] : [],
        pointRadius: netDut ? 0 : 4,
        borderWidth: 2,
        spanGaps: false
    };
}

// 7. Ve bieu do
function veBieuDo(id, ds, donVi, thang, tieuDe) {
    if (bieuDo[id]) bieuDo[id].destroy();

    if (thang === "logarithmic") {
        ds.forEach(d => d.data.forEach(p => {
            if (!(p.y > 0)) p.y = null;
        }));
    }

    bieuDo[id] = new Chart($(id), {
        type: "line",
        data: { datasets: ds },

        plugins: [{
            id: "nenTrang",
            beforeDraw(chart) {
                const { ctx, width, height } = chart;
                ctx.save();
                ctx.globalCompositeOperation = "destination-over";
                ctx.fillStyle = "white";
                ctx.fillRect(0, 0, width, height);
                ctx.restore();
            }
        }],

        options: {
            responsive: true,
            maintainAspectRatio: false,
            animation: false,
            plugins: {
                title: { display: true, text: tieuDe }
            },
            scales: {
                x: {
                    type: (id === "chartCompareTime" ||
                        id === "chartCompareOps") &&
                        thang === "logarithmic"
                        ? "logarithmic" : "linear",

                    title: { display: true, text: "Số thành phố (n)" }
                },
                y: {
                    type: thang,
                    title: { display: true, text: donVi }
                }
            }
        }
    });
}

// 8. Ve thuc nghiem va ly thuyet
function veRieng(id, ten, a, cot, donVi, thang, loai) {
    const tiSo = a.filter(d =>
        d[cot] > 0 &&
        Number.isFinite(lyThuyet(ten, d.n, cot)) &&
        lyThuyet(ten, d.n, cot) > 0
    ).map(d => Math.log(d[cot] / lyThuyet(ten, d.n, cot)));

    const c = tiSo.length ? Math.exp(trungBinh(tiSo)) : null;

    const lt = a.map(d => ({
        n: d.n,
        giaTri: c === null ? null : c * lyThuyet(ten, d.n, cot)
    }));

    let nhan = "Lý thuyết";

    if (ten === "Branch and Bound")
        nhan = "Tham chiếu O(n²·n!)";

    if (ten === "2-Opt")
        nhan = "Tham chiếu một lượt quét";

    veBieuDo(id, [
        taoDuong("Thực nghiệm", a, cot, "#2563eb"),
        taoDuong(nhan, lt, "giaTri", "#ea580c", true)
    ], donVi, thang, `${ten} - ${loai}`);
}

// 9. Ve bieu do so sanh
function veSoSanh(id, loai, cot, donVi, thang, danhSach) {
    const ds = danhSach.map(ten => {
        const a = thongKe.filter(d =>
            d.algorithm === ten && d.type === loai);

        const duong = taoDuong(ten, a, cot, mau[thuatToan.indexOf(ten)]);

        //Chinh khoang cach cua cac diem tren bieu do sai lech
        if (id === "chartGap") {
            duong.data = duong.data.filter(p => Number.isFinite(p.y));
        }

        return duong;
    }).filter(d => d.data.some(p => Number.isFinite(p.y)));

    veBieuDo(id, ds, donVi, thang, `${donVi} - ${loai}`);
}

// 10. Cap nhat bieu do va bang thong ke
function capNhat() {
    if (!thongKe.length) return;

    const ten = $("thuatToan").value;
    const loai = $("loaiDuLieu").value;
    const thang = $("thangDo").value;

    const a = thongKe.filter(d =>
        d.algorithm === ten && d.type === loai);

    $("ghiChu").textContent = a.length
        ? "Thống kê các lượt SUCCESS. Đường lý thuyết được nhân hệ số. Thang log không hiển thị giá trị 0."
        : "Không có số liệu cho lựa chọn này.";

    veRieng("chartTime", ten, a, "mean_time_ms",
        "Thời gian (ms)", thang, loai);

    veRieng("chartOps", ten, a, "mean_operations",
        "Số phép toán", thang, loai);

    veSoSanh("chartCompareTime", loai, "mean_time_ms",
        "Thời gian (ms)", thang, thuatToan);

    veSoSanh("chartCompareOps", loai, "mean_operations",
        "Số phép toán đại diện", thang, thuatToan);

    veSoSanh("chartGap", loai, "mean_gap_percent",
        "Sai lệch (%)", "linear", ["Nearest Neighbor", "2-Opt"]);

    const tbody = $("bangThongKe");
    tbody.replaceChildren();

    for (const d of thongKe.filter(d => d.type === loai)) {
        const tr = tbody.insertRow();

        for (const x of Object.values(d)) {
            tr.insertCell().textContent = x === null ? "N/A"
                : typeof x === "number" ? Number(x.toPrecision(9))
                    : x;
        }
    }
}

// 11. Xuat file PNG
function taiAnh(id) {
    if (!bieuDo[id]) return alert("Chưa có biểu đồ.");

    const link = document.createElement("a");
    link.href = bieuDo[id].toBase64Image();
    link.download = `${id}_${bieuDo[id].options.plugins.title.text}.png`;
    link.click();
}

// 12. Xuat CSV tong hop
function xuatCSV() {
    if (!thongKe.length) return alert("Chưa có số liệu.");

    const csv = [
        Object.keys(thongKe[0]).join(","),
        ...thongKe.map(d =>
            Object.values(d).map(x => x ?? "").join(","))
    ].join("\n");

    const blob = new Blob(["\uFEFF", csv], {
        type: "text/csv;charset=utf-8"
    });

    const url = URL.createObjectURL(blob);
    const link = document.createElement("a");

    link.href = url;
    link.download = "summary_results.csv";
    link.click();

    URL.revokeObjectURL(url);
}
