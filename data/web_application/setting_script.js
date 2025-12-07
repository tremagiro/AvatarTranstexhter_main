let downloadFile = false;
let updateList = false;
let toggleStates = {}; 
let moveEnable = false;


function adjustUnits() {
    let container = document.querySelector(".container");
    let containerWidth = container.clientWidth;
    let containerHeight = container.clientHeight;

    // 画像の基準サイズ（960×540）
    let baseWidth = 960;
    let baseHeight = 540;

    // スケール比率（画像サイズに対してどれくらいの大きさか）
    let scaleX = containerWidth / baseWidth;
    let scaleY = containerHeight / baseHeight;
    let scale = Math.min(scaleX, scaleY); // 縦横どちらか小さい方に合わせる

    //各操作ユニットの位置
    let units = [
        { id: "right-shoulder-roll", x: -90, y: 5 },
        { id: "right-sholder-pitch", x: -90, y: 81 },
        { id: "right-elbow-pitch", x: -90, y: 157 },
        { id: "body-lift", x: -90, y: 233},
        { id: "right-foot-yaw", x: -90, y: 309 },
        { id: "right-foot-roll", x: -90, y: 385 },
        { id: "body-pitch", x: -90, y: 461 },
        { id: "left-foot-roll", x: 600, y: 465 },
        { id: "left-foot-yaw", x: 600, y: 389 },
        { id: "backpack-pitch", x: 600, y: 313 },
        { id: "left-elbow-pitch", x: 600, y: 237 },
        { id: "left-sholder-pitch", x: 600, y: 161 },
        { id: "left-sholder-roll", x: 600, y: 85 },
        { id: "left-eye-roll", x: 380, y: 125 },
        { id: "right-eye-roll", x: 160, y: 125 },
        { id: "save-button", x:880, y:14 },
        { id: "downlodad-button", x:880, y:43 },
        { id: "read-button", x:880, y:90 },
        { id: "motion-select", x: 300, y: 10 },
        // { id: "save-ssid-button", x:810, y: 220},
        // { id: "ssid", x:570, y: 10 },
        // { id: "ssid-pass", x:570, y: 60 },
        // { id: "mode-radio", x: 570, y: 110 },
        { id: "battery_label", x: 770, y: 10 },
        { id: "move-enable", x: 600, y: 49 }
    ];

    let pages = [
        { id:"motion-page", x: 600, y: 10 }
    ];

    //画像サイズに合わせて操作ユニットの場所とサイズを変更
    units.forEach(unit => {
        let element = document.querySelector(`[data-id='${unit.id}'], #${unit.id}`);
        if (element) {
            let newX = unit.x * scaleX; // 横位置
            let newY = unit.y * scaleY; // 縦位置
            element.style.left = `${newX}px`;
            element.style.top = `${newY}px`;
            element.style.transform = `scale(${scale})`; // サイズも拡縮
        }
    });

    pages.forEach(page => {
        let element = document.querySelector(`[data-id='${page.id}'], #${page.id}`);
        if (element) {
            let newX = page.x * scaleX; // 横位置
            let newY = page.y * scaleY; // 縦位置
            element.style.left = `${newX}px`;
            element.style.top = `${newY}px`;
            element.style.transform = `scale(${scale})`; // サイズも拡縮
        }
    });
}

// 画面サイズ変更時に調整
window.addEventListener("resize", adjustUnits);
window.addEventListener("load", adjustUnits);

const socket = new WebSocket('ws://' + location.hostname + ':81/', ['arduino']);
let receivedData = {};

socket.onopen = function () {
    console.log('WebSocket 接続成功');
    console.log("")
    //updateList = true;
};

socket.onerror = function (error) {
    console.error('WebSocket エラー:', error);
};

socket.onclose = function () {
    console.warn('WebSocket 切断');
};

socket.onmessage = function (event) {
    console.log('WebSocket 受信');
    if(downloadFile == true){
        console.log('設定ファイルのダウンロード');
        try {
            const settingData = event.data;
            const blob = new Blob([settingData], { type: "application/json" });
            const downloadLink = document.createElement("a");
            downloadLink.href = URL.createObjectURL(blob);
            downloadLink.download = "TransthctorAvatorSetting.json";
            document.body.appendChild(downloadLink);
            downloadLink.click();
            document.body.removeChild(downloadLink);
        } catch (error) {
            console.error("受信データの解析エラー", error);
        }
        downloadFile = false;
    }else{
        console.log('現在の稼働部の数値を更新');
        try {
            let data = JSON.parse(event.data);
            console.log(data);
            if (data.id && data.value !== undefined) {
                let unit = document.querySelector(`[data-id='${data.id}']`);
                if ((data.id == "ssid" || data.id == "ssid-pass") && unit) {
                    let inputText = unit.querySelector("input[type='text']");
                    inputText.value = data.value
                    console.log("read :", inputText.value);
                }else if(data.id == "add_motion_name"){
                    let motionSelect = document.getElementById("motion-select");
                    motionSelect.add(new Option(data.value, data.value));
                }
                else if(data.id == "battery"){
                    let batteryDisplay = document.querySelector('[data-id="battery_label"]');
                    let batteryOutput = batteryDisplay.querySelectorAll('.label')[1];
                    batteryOutput.textContent = String(data.value / 1000) + "[V]";
                }   
                else if (unit) {
                    let numberInput = unit.querySelector("input[type='number']");
                    let rangeInput = unit.querySelector("input[type='range']");
                    let value = parseInt(data.value, 10);
                    numberInput.value = value;
                    rangeInput.value = value;
                    console.log("read :", numberInput.value, ":", rangeInput.value);
                
                    let toggleInput = unit.querySelector("input[type='checkbox']");
                    if (toggleInput) {
                        toggleInput.checked = !data.enable;
                        toggleStates[data.id] = !data.enable;
                
                        if (numberInput) numberInput.disabled = toggleInput.checked;
                        if (rangeInput) rangeInput.disabled = toggleInput.checked;
                    }
                }
            }
        } catch (error) {
            console.error("受信データの解析エラー", error);
        }
    }
};

function sendValue(id, value, enable) {
    let sendData = {[id]: [{value: value, enable: enable}]};
    if (socket.readyState == WebSocket.OPEN) {
        socket.send(JSON.stringify(sendData));
    }
    console.log(JSON.stringify(sendData));
}

document.querySelectorAll(".unit").forEach(unit => {
    let numberInput = unit.querySelector("input[type='number']");
    let rangeInput = unit.querySelector("input[type='range']");
    let cheackInput = unit.querySelector("checkbox");
    let selectInput = unit.querySelector("select");
    let unitId = unit.getAttribute("data-id");

    function updateValue(value) {
        if (numberInput) numberInput.value = value;
        if (rangeInput) rangeInput.value = value;
        const checkInput = unit.querySelector("input[type='checkbox']");
        const enabled = checkInput ? checkInput.checked : false;
        sendValue(unitId, value, !enabled);
    }

    if (numberInput && rangeInput) {
        numberInput.addEventListener("input", () => updateValue(parseInt(numberInput.value, 10)));
        rangeInput.addEventListener("input", () => updateValue(parseInt(rangeInput.value, 10)));
    }

    if (selectInput) {
        selectInput.addEventListener("change", () => {
            const checkInput = unit.querySelector("input[type='checkbox']");
            const enabled = checkInput ? checkInput.checked : false;
            sendValue(unitId, selectInput.value, !enabled );
        });
    }

    // let radioInput = unit.querySelector("input[type='radio']");
    // if (radioInput) {
    //     radioInput.addEventListener("click", () => {
    //         let currentState = toggleStates[unitId] || false;
    //         let newState = !currentState;
    //         toggleStates[unitId] = newState;
    //         sendValue(unitId, newState);
    //         console.log(`トグル ${unitId} :`, newState);
    //     });
    // }

    let checkbox = unit.querySelector("input[type='checkbox']");
    if (checkbox) {
        const numberInput = unit.querySelector("input[type='number']");
        const rangeInput = unit.querySelector("input[type='range']");

        checkbox.addEventListener("change", () => {
            const enabled = checkbox.checked;
            if (numberInput) numberInput.disabled = enabled;
            if (rangeInput) rangeInput.disabled = enabled;
            const currentValue = rangeInput ? parseInt(rangeInput.value, 10) : 0;
            toggleStates[unitId] = enabled;
            sendValue(unitId, currentValue, !enabled);
            console.log(`チェック状態 ${unitId} :`, !enabled);
        });
    }


});

// 設定ファイルダウンロード用ボタンのイベント
document.getElementById("downlodad-button").addEventListener("click", function () {
    console.log("ダウンロードボタンイベントの発生")
    downloadFile = true;
    sendValue("download", 0, 0);
});

// 現在の値を保存するためのボタン
document.getElementById("save-button").addEventListener("click", function () {
    console.log("保存ボタンイベントの発生")
    sendValue("save", 0, 0);
});

// JSONファイル読み込みボタンのイベント
document.getElementById("read-button").addEventListener("click", function () {
    console.log("JSONファイルを読み込んで送信します");
    let input = document.createElement("input");
    input.type = "file";
    input.accept = "application/json";

    input.addEventListener("change", function (event) {
        let file = event.target.files[0];
        if (!file) return;

        let reader = new FileReader();
        reader.onload = function (e) {
            try {
                const jsonText = e.target.result;
                if (socket.readyState === WebSocket.OPEN) {
                    sendValue("read", 0, 0);
                    socket.send(jsonText); // JSONそのままを一文で送信
                    sendValue("save", 0, 0);
                    console.log("送信完了:", jsonText);
                } else {
                    console.error("WebSocketが接続されていません");
                }
            } catch (error) {
                console.error("JSON ファイル送信エラー:", error);
            }
        };

        reader.readAsText(file);
    });

    input.click();
});

// 動力の有効化・無効化
document.addEventListener("DOMContentLoaded", () => {
    const moveEnableCheckbox = document.querySelector('[data-id="move-enable"] input[type="checkbox"]');
    if (moveEnableCheckbox) {
        moveEnableCheckbox.addEventListener("change", () => {
            const isChecked = moveEnableCheckbox.checked;
            console.log("動力の有効化:", isChecked);
            sendValue("move-enable", isChecked, 0);
        });
    }
});

// // SSIDを保存するためのボタン
// document.getElementById("save-ssid-button").addEventListener("click", function () {
//     console.log("SSIDの保存");
//     let ssidInput = document.querySelector("[data-id='ssid'] input");
//     let passInput = document.querySelector("[data-id='ssid-pass'] input");

//     let ssid = ssidInput ? ssidInput.value : "";
//     let pass = passInput ? passInput.value : "";

//     sendValue("ssid-info", 0); // 保存のトリガー（任意）
//     sendValue(ssid, 0);   // SSIDを送信
//     sendValue(pass, 0); // パスワードを送信
// });
