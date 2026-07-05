function loadValues() {
    // document.getElementById("textSliderValue").innerHTML = document.getElementById("pwmSlider").value;
}

function toggleAdvancedSettings(){
    var brightnessBasic = document.getElementById("singleSlider");
    var brightnessBasicValue = document.getElementById("textSliderValue");

    var brightnessAdvanced = document.getElementById("dualSlider");
    var timeAdvanced = document.getElementById("delaySettings");
    var powerAdvanced = document.getElementById("advancedPowerSettings");

    if (brightnessAdvanced.style.display === "none") {
        brightnessAdvanced.style.display = "flex";
        brightnessBasic.style.display = "none";
        brightnessBasicValue.style.visibility = "hidden";
    } else {
        brightnessAdvanced.style.display = "none";
        brightnessBasic.style.display = "flex";
        brightnessBasicValue.style.visibility = "visible";
    }

    if (timeAdvanced.style.display === "none") {
        timeAdvanced.style.display = "block";
    } else {
        timeAdvanced.style.display = "none";
    }

    if (powerAdvanced.style.display === "none") {
        powerAdvanced.style.display = "block";
    } else {
        powerAdvanced.style.display = "none";
    }
}

function updateSliderPWM(element) {
    const sliderValue = document.getElementById("pwmSlider").value;
    document.getElementById("textSliderValue").innerHTML = sliderValue;
    console.log(sliderValue);

    const xhr = new XMLHttpRequest();
    xhr.open("GET", "/slider?value=" + sliderValue, true);
    xhr.send();
}

function updateDualSliderPWM() {
    const leftPWM = document.getElementById("pwmSliderLeft").value;
    const rightPWM = document.getElementById("pwmSliderRight").value;
    console.log("Left PWM: " + leftPWM + " Right PWM: " + rightPWM);

    document.getElementById("sliderLeftValue").innerHTML = leftPWM;
    document.getElementById("sliderRightValue").innerHTML = rightPWM;

    const xhr = new XMLHttpRequest();
    xhr.open(
        "GET",
        "/dualSlider?leftPWM=" + leftPWM + "&rightPWM=" + rightPWM,
        true
    );
    xhr.send();
}

function saveTimes() {
    const onTime = document.getElementById("onTime").value;
    const offTime = document.getElementById("offTime").value;
    console.log("On Time: " + onTime + " Off Time: " + offTime);

    const xhr = new XMLHttpRequest();
    xhr.open(
        "GET",
        "/saveTimes?onTime=" + onTime + "&offTime=" + offTime,
        true
    );
    xhr.send();

    const timeAdvanced = document.getElementById("delaySettings");
    if (timeAdvanced.style.display !== "none"){


        const onLR = document.getElementById("onDelay").checked;
        const offLR = document.getElementById("offDelay").checked;
        const LR = onLR + 10*offLR;

        const onDelay = document.getElementById("onDelayTime").value;
        const offDelay = document.getElementById("offDelayTime").value;


        const xhr2 = new XMLHttpRequest();
        xhr2.open(
            "GET",
            "/saveDelays?onDelay=" + onDelay + "&offDelay=" + offDelay + "&LR=" + LR,
            true
        );
        xhr2.send();
    }
}

function toggleLight() {
    const currentMode = document.getElementById("lightState").innerHTML;
    const mode = (currentMode === "ON") ? "off" : "on";

    document.getElementById("lightState").innerHTML = mode.toUpperCase();

    //checks advanced buttons
    const leftPower = document.getElementById("leftPower");
    const rightPower = document.getElementById("rightPower");
    if (mode === "off") {
        leftPower.checked = false;
        rightPower.checked = false;
    } if (mode === "on" && !leftPower.checked && !rightPower.checked) {
        leftPower.checked = true;
        rightPower.checked = true;
    }

    const toggleBtn = document.getElementById("toggleLightBtn");
    if (toggleBtn) {
        const isOn = mode === "on";
        toggleBtn.classList.toggle("is-on", isOn);
        toggleBtn.classList.toggle("is-off", !isOn);
    }

    console.log("Light Mode: " + mode);

    const xhr = new XMLHttpRequest();
    xhr.open("GET", "/toggleLight?mode=" + mode, true);
    xhr.send();
}

function toggleSeparatePower() {
    const leftPower = document.getElementById("leftPower").checked;
    const rightPower = document.getElementById("rightPower").checked;

    if (leftPower || rightPower) {
        document.getElementById("lightState").innerHTML = "ON";
    } else {
        document.getElementById("lightState").innerHTML = "OFF";
    }

    const currentMode = document.getElementById("lightState").innerHTML;
    const mode = (currentMode === "ON") ? "on" : "off";

    const toggleBtn = document.getElementById("toggleLightBtn");
    if (toggleBtn) {
        const isOn = mode === "on";
        toggleBtn.classList.toggle("is-on", isOn);
        toggleBtn.classList.toggle("is-off", !isOn);
    }


    const xhr = new XMLHttpRequest();
    xhr.open("GET", "/setDualPower?leftPower=" + (leftPower) + "&rightPower=" + (rightPower), true);
    xhr.send();
}