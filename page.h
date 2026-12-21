// Web page served by the arm.
// Lives in its own file because the Arduino IDE struggles with very long strings in the .ino.
#pragma once
#include <Arduino.h>

static const char PAGE[] PROGMEM = R"HTML(<!doctype html>
<html lang="en">
  <head>
    <meta charset="utf-8" />
    <meta name="viewport" content="width=device-width,initial-scale=1" />
    <title>TechsPassion Arm</title>
    <link
      rel="icon"
      href="data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjE4IDE4IDM2NCAzNjQiPjxyZWN0IHg9IjE4IiB5PSIxOCIgd2lkdGg9IjM2NCIgaGVpZ2h0PSIzNjQiIHJ4PSI2NSIgZmlsbD0iIzBiMTEyMCIvPjxnIGZpbGw9Im5vbmUiIHN0cm9rZT0iIzRjOTZkNyIgc3Ryb2tlLXdpZHRoPSI3LjciIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+PHJlY3QgeD0iMTQwIiB5PSIxNDQuMyIgd2lkdGg9IjExNC45IiBoZWlnaHQ9IjExNS4xIiByeD0iMyIvPjxwYXRoIGQ9Ik0xNjUuMyA0OC40SDE4OC41QTEwIDEwIDAgMCAxIDE5OC41IDU4LjRWMTMwLjdNMTczLjMgODcuM1YxMzAuN00yMjUuOCA4Ny4zVjEzMC43TTg2LjMgMTY5LjJIMTI5LjVNODYuMyAyMjMuOUgxMjkuNU0xMjkuNSAxOTguNUg1NkExMCAxMCAwIDAgMCA0NiAyMDguNVYyMzEuN00yNzEuMyAxNzUuOEgzMTQuN00yNzEuMyAyMzAuNEgzMTQuN00yNjkuMyAyMDFIMzQxLjNBMTAgMTAgMCAwIDAgMzUxLjMgMTkxVjE3MC4zTTE2OC44IDI2OS4zVjMxMi43TTIyMS40NSAyNjkuM1YzMTIuN00xOTMuOSAyNjkuM1YzNDEuNzVBMTAgMTAgMCAwIDAgMjAzLjkgMzUxLjc1SDIyNi43Ii8+PC9nPjxnIGZpbGw9Im5vbmUiIHN0cm9rZT0iI2ZmZmZmZiIgc3Ryb2tlLXdpZHRoPSI4LjUiPjxjaXJjbGUgY3g9IjM1MS42IiBjeT0iMTM4LjYiIHI9IjI0Ii8+PGNpcmNsZSBjeD0iNDguNSIgY3k9IjI2My4zIiByPSIyNCIvPjwvZz48cGF0aCBkPSJNMTc1LjIgMTY4LjJIMjE4LjZBMTUuMiAxNS4yIDAgMCAxIDIxOC42IDE5OC42SDE3NS4yQTE1LjIgMTUuMiAwIDAgMSAxNzUuMiAxNjguMlpNMTY0LjUgMTgzLjNhMTAuOCAxMC44IDAgMSAwIDIxLjYgMGExMC44IDEwLjggMCAxIDAgLTIxLjYgMFpNMjA4LjUgMTgzLjNhMTAuOCAxMC44IDAgMSAwIDIxLjYgMGExMC44IDEwLjggMCAxIDAgLTIxLjYgMFoiIGZpbGw9IiNmZmZmZmYiIGZpbGwtcnVsZT0iZXZlbm9kZCIvPjxnIGZpbGw9IiNjZjE3MTciPjxjaXJjbGUgY3g9IjE3NS41IiBjeT0iMTgzLjUiIHI9IjQuNiIvPjxjaXJjbGUgY3g9IjIxOS41IiBjeT0iMTgzLjUiIHI9IjQuNiIvPjwvZz48ZyBmaWxsPSJub25lIiBzdHJva2U9IiNmZmZmZmYiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCI+PGNsaXBQYXRoIGlkPSJtZiI+PHJlY3QgeD0iMTY5LjkiIHk9IjIxOC45IiB3aWR0aD0iNTUuMiIgaGVpZ2h0PSIxNi4yIiByeD0iOC4xIi8+PC9jbGlwUGF0aD48ZyBjbGlwLXBhdGg9InVybCgjbWYpIiBzdHJva2Utd2lkdGg9IjEuNiI+PHBhdGggZD0iTTE3NCAyMTguOVYyMzUuMU0xODMuNSAyMTguOVYyMzUuMU0xOTIuNSAyMTguOVYyMzUuMU0yMDEgMjE4LjlWMjM1LjFNMjEwIDIxOC45VjIzNS4xTTIxOSAyMTguOVYyMzUuMSIvPjxwYXRoIGQ9Ik0xNjkuOSAyMjYuOUgyMjUuMTAwMDAwMDAwMDAwMDIiIHN0cm9rZS13aWR0aD0iMiIvPjwvZz48cmVjdCB4PSIxNjkuOSIgeT0iMjE4LjkiIHdpZHRoPSI1NS4yIiBoZWlnaHQ9IjE2LjIiIHJ4PSI4LjEiIHN0cm9rZS13aWR0aD0iMi44Ii8+PC9nPjwvc3ZnPg=="
    />
    <style>
      :root {
        --blue: #0071c5;
        --light: #4c96d7;
        --red: #cf1717;
        --navy: #0d1b2a;
        --card: #14263a;
        --line: #24405e;
        --text: #e8eef5;
        --dim: #93a8bd;
      }
      * {
        box-sizing: border-box;
      }
      body {
        margin: 0;
        background: var(--navy);
        color: var(--text);
        font:
          15px/1.4 system-ui,
          Segoe UI,
          Arial,
          sans-serif;
      }
      header {
        display: flex;
        align-items: center;
        gap: 12px;
        padding: 10px 16px;
        background: #0a1522;
        border-bottom: 1px solid var(--line);
        flex-wrap: wrap;
      }
      header b {
        font-size: 18px;
        letter-spacing: 0.5px;
      }
      header b span {
        color: var(--light);
      }
      .chip {
        font-size: 12px;
        padding: 3px 8px;
        border-radius: 10px;
        background: var(--card);
        border: 1px solid var(--line);
        color: var(--dim);
      }
      .chip.ok {
        color: #8fe3a1;
        border-color: #2f6b3e;
      }
      .chip.bad {
        color: #ff9a9a;
        border-color: #7a2a2a;
      }
      main {
        display: grid;
        grid-template-columns: minmax(300px, 1.15fr) minmax(300px, 1fr);
        gap: 14px;
        padding: 14px;
        max-width: 1400px;
        margin: auto;
      }
      @media (max-width: 820px) {
        main {
          grid-template-columns: 1fr;
        }
      }
      section {
        min-width: 0;
      }
      .card {
        background: var(--card);
        border: 1px solid var(--line);
        border-radius: 10px;
        padding: 12px;
      }
      h3 {
        margin: 0 0 10px;
        font-size: 14px;
        text-transform: uppercase;
        letter-spacing: 1px;
        color: var(--dim);
      }
      #cam {
        width: 100%;
        border-radius: 8px;
        background: #000;
        display: block;
        min-height: 200px;
      }
      .row {
        display: flex;
        gap: 8px;
        flex-wrap: wrap;
        align-items: center;
      }
      button {
        background: var(--blue);
        color: #fff;
        border: 0;
        border-radius: 7px;
        padding: 8px 12px;
        font: inherit;
        cursor: pointer;
      }
      button.alt {
        background: #24405e;
      }
      button.red {
        background: var(--red);
      }
      button.sm {
        padding: 4px 9px;
        font-size: 13px;
      }
      @media (pointer: coarse) {
        button.sm {
          padding: 9px 12px;
          font-size: 14px;
        }
      }
      .tw {
        overflow-x: auto;
      }
      button:active {
        transform: translateY(1px);
      }
      .joint {
        display: grid;
        grid-template-columns: 84px 1fr 62px;
        gap: 8px;
        align-items: center;
        padding: 8px 0;
        border-bottom: 1px solid var(--line);
      }
      .joint:last-child {
        border: 0;
      }
      .joint .n {
        font-weight: 600;
      }
      .joint .v {
        text-align: right;
        font-variant-numeric: tabular-nums;
      }
      .joint .ctl {
        grid-column: 1/-1;
        display: flex;
        gap: 6px;
        flex-wrap: wrap;
      }
      .joint.off .n {
        color: var(--dim);
      }
      input[type='range'] {
        width: 100%;
        accent-color: var(--light);
      }
      input[type='number'],
      select {
        width: 70px;
        background: #0a1522;
        color: var(--text);
        border: 1px solid var(--line);
        border-radius: 6px;
        padding: 4px;
      }
      label {
        color: var(--dim);
        font-size: 13px;
      }
      table {
        width: 100%;
        border-collapse: collapse;
        font-size: 13px;
      }
      td,
      th {
        padding: 4px;
        border-bottom: 1px solid var(--line);
        text-align: left;
      }
      .dim {
        color: var(--dim);
        font-size: 13px;
      }
      .grid2 {
        display: grid;
        grid-template-columns: 1fr 1fr;
        gap: 14px;
      }
      @media (max-width: 820px) {
        .grid2 {
          grid-template-columns: 1fr;
        }
      }
      #msg {
        position: fixed;
        bottom: 14px;
        left: 50%;
        transform: translateX(-50%);
        background: #000c;
        padding: 8px 14px;
        border-radius: 8px;
        display: none;
      }
      kbd {
        background: #0a1522;
        border: 1px solid var(--line);
        border-radius: 4px;
        padding: 0 5px;
        font-size: 12px;
      }
    </style>
  </head>
  <body>
    <header>
      <svg
        style="height: 40px; width: auto; display: block"
        xmlns="http://www.w3.org/2000/svg"
        viewBox="0 24 841 352"
        role="img"
        aria-label="TechsPassion"
      >
        <title>TechsPassion</title>
        <g fill="none" stroke="#4c96d7" stroke-width="7.7" stroke-linecap="round" stroke-linejoin="round">
          <rect x="140" y="144.3" width="114.9" height="115.1" rx="3" />
          <path
            d="M165.3 48.4H188.5A10 10 0 0 1 198.5 58.4V130.7M173.3 87.3V130.7M225.8 87.3V130.7M86.3 169.2H129.5M86.3 223.9H129.5M129.5 198.5H56A10 10 0 0 0 46 208.5V231.7M271.3 175.8H314.7M271.3 230.4H314.7M269.3 201H341.3A10 10 0 0 0 351.3 191V170.3M168.8 269.3V312.7M221.45 269.3V312.7M193.9 269.3V341.75A10 10 0 0 0 203.9 351.75H226.7"
          />
        </g>
        <g fill="none" stroke="#ffffff" stroke-width="8.5">
          <circle cx="351.6" cy="138.6" r="24" />
          <circle cx="48.5" cy="263.3" r="24" />
        </g>
        <path
          d="M175.2 168.2H218.6A15.2 15.2 0 0 1 218.6 198.6H175.2A15.2 15.2 0 0 1 175.2 168.2ZM164.5 183.3a10.8 10.8 0 1 0 21.6 0a10.8 10.8 0 1 0 -21.6 0ZM208.5 183.3a10.8 10.8 0 1 0 21.6 0a10.8 10.8 0 1 0 -21.6 0Z"
          fill="#ffffff"
          fill-rule="evenodd"
        />
        <g fill="#cf1717">
          <circle cx="175.5" cy="183.5" r="4.6" />
          <circle cx="219.5" cy="183.5" r="4.6" />
        </g>
        <g fill="none" stroke="#ffffff" stroke-linecap="round">
          <clipPath id="mtechspassion-lockup-dark">
            <rect x="169.9" y="218.9" width="55.2" height="16.2" rx="8.1" />
          </clipPath>
          <g clip-path="url(#mtechspassion-lockup-dark)" stroke-width="1.6">
            <path
              d="M174 218.9V235.1M183.5 218.9V235.1M192.5 218.9V235.1M201 218.9V235.1M210 218.9V235.1M219 218.9V235.1"
            />
            <path d="M169.9 226.9H225.10000000000002" stroke-width="2" />
          </g>
          <rect x="169.9" y="218.9" width="55.2" height="16.2" rx="8.1" stroke-width="2.8" />
        </g>
        <g transform="translate(421 216) scale(0.029332)">
          <path
            fill="#ffffff"
            d="M479 0V-1218H44V-1466H1209V-1218H775V0ZM1861.0 -338 2141.0 -291Q2087.0 -137 1970.5 -56.5Q1854.0 24 1679.0 24Q1402.0 24 1269.0 -157Q1164.0 -302 1164.0 -523Q1164.0 -787 1302.0 -936.5Q1440.0 -1086 1651.0 -1086Q1888.0 -1086 2025.0 -929.5Q2162.0 -773 2156.0 -450H1452.0Q1455.0 -325 1520.0 -255.5Q1585.0 -186 1682.0 -186Q1748.0 -186 1793.0 -222.0Q1838.0 -258 1861.0 -338ZM1877.0 -622Q1874.0 -744 1814.0 -807.5Q1754.0 -871 1668.0 -871Q1576.0 -871 1516.0 -804Q1456.0 -737 1457.0 -622ZM3311.0 -748 3034.0 -698Q3020.0 -781 2970.5 -823.0Q2921.0 -865 2842.0 -865Q2737.0 -865 2674.5 -792.5Q2612.0 -720 2612.0 -550Q2612.0 -361 2675.5 -283.0Q2739.0 -205 2846.0 -205Q2926.0 -205 2977.0 -250.5Q3028.0 -296 3049.0 -407L3325.0 -360Q3282.0 -170 3160.0 -73.0Q3038.0 24 2833.0 24Q2600.0 24 2461.5 -123.0Q2323.0 -270 2323.0 -530Q2323.0 -793 2462.0 -939.5Q2601.0 -1086 2838.0 -1086Q3032.0 -1086 3146.5 -1002.5Q3261.0 -919 3311.0 -748ZM3804.0 -1466V-927Q3940.0 -1086 4129.0 -1086Q4226.0 -1086 4304.0 -1050.0Q4382.0 -1014 4421.5 -958.0Q4461.0 -902 4475.5 -834.0Q4490.0 -766 4490.0 -623V0H4209.0V-561Q4209.0 -728 4193.0 -773.0Q4177.0 -818 4136.5 -844.5Q4096.0 -871 4035.0 -871Q3965.0 -871 3910.0 -837.0Q3855.0 -803 3829.5 -734.5Q3804.0 -666 3804.0 -532V0H3523.0V-1466ZM4676.0 -303 4958.0 -346Q4976.0 -264 5031.0 -221.5Q5086.0 -179 5185.0 -179Q5294.0 -179 5349.0 -219Q5386.0 -247 5386.0 -294Q5386.0 -326 5366.0 -347Q5345.0 -367 5272.0 -384Q4932.0 -459 4841.0 -521Q4715.0 -607 4715.0 -760Q4715.0 -898 4824.0 -992.0Q4933.0 -1086 5162.0 -1086Q5380.0 -1086 5486.0 -1015.0Q5592.0 -944 5632.0 -805L5367.0 -756Q5350.0 -818 5302.5 -851.0Q5255.0 -884 5167.0 -884Q5056.0 -884 5008.0 -853Q4976.0 -831 4976.0 -796Q4976.0 -766 5004.0 -745Q5042.0 -717 5266.5 -666.0Q5491.0 -615 5580.0 -541Q5668.0 -466 5668.0 -332Q5668.0 -186 5546.0 -81.0Q5424.0 24 5185.0 24Q4968.0 24 4841.5 -64.0Q4715.0 -152 4676.0 -303Z"
          />
          <path
            fill="#4c96d7"
            transform="translate(5767.0 0)"
            d="M149 0V-1466H624Q894 -1466 976 -1444Q1102 -1411 1187.0 -1300.5Q1272 -1190 1272 -1015Q1272 -880 1223.0 -788.0Q1174 -696 1098.5 -643.5Q1023 -591 945 -574Q839 -553 638 -553H445V0ZM445 -1218V-802H607Q782 -802 841.0 -825.0Q900 -848 933.5 -897.0Q967 -946 967 -1011Q967 -1091 920.0 -1143.0Q873 -1195 801 -1208Q748 -1218 588 -1218ZM1723.0 -738 1468.0 -784Q1511.0 -938 1616.0 -1012.0Q1721.0 -1086 1928.0 -1086Q2116.0 -1086 2208.0 -1041.5Q2300.0 -997 2337.5 -928.5Q2375.0 -860 2375.0 -677L2372.0 -349Q2372.0 -209 2385.5 -142.5Q2399.0 -76 2436.0 0H2158.0Q2147.0 -28 2131.0 -83Q2124.0 -108 2121.0 -116Q2049.0 -46 1967.0 -11.0Q1885.0 24 1792.0 24Q1628.0 24 1533.5 -65.0Q1439.0 -154 1439.0 -290Q1439.0 -380 1482.0 -450.5Q1525.0 -521 1602.5 -558.5Q1680.0 -596 1826.0 -624Q2023.0 -661 2099.0 -693V-721Q2099.0 -802 2059.0 -836.5Q2019.0 -871 1908.0 -871Q1833.0 -871 1791.0 -841.5Q1749.0 -812 1723.0 -738ZM2099.0 -510Q2045.0 -492 1928.0 -467.0Q1811.0 -442 1775.0 -418Q1720.0 -379 1720.0 -319Q1720.0 -260 1764.0 -217.0Q1808.0 -174 1876.0 -174Q1952.0 -174 2021.0 -224Q2072.0 -262 2088.0 -317Q2099.0 -353 2099.0 -454ZM2553.0 -303 2835.0 -346Q2853.0 -264 2908.0 -221.5Q2963.0 -179 3062.0 -179Q3171.0 -179 3226.0 -219Q3263.0 -247 3263.0 -294Q3263.0 -326 3243.0 -347Q3222.0 -367 3149.0 -384Q2809.0 -459 2718.0 -521Q2592.0 -607 2592.0 -760Q2592.0 -898 2701.0 -992.0Q2810.0 -1086 3039.0 -1086Q3257.0 -1086 3363.0 -1015.0Q3469.0 -944 3509.0 -805L3244.0 -756Q3227.0 -818 3179.5 -851.0Q3132.0 -884 3044.0 -884Q2933.0 -884 2885.0 -853Q2853.0 -831 2853.0 -796Q2853.0 -766 2881.0 -745Q2919.0 -717 3143.5 -666.0Q3368.0 -615 3457.0 -541Q3545.0 -466 3545.0 -332Q3545.0 -186 3423.0 -81.0Q3301.0 24 3062.0 24Q2845.0 24 2718.5 -64.0Q2592.0 -152 2553.0 -303ZM3692.0 -303 3974.0 -346Q3992.0 -264 4047.0 -221.5Q4102.0 -179 4201.0 -179Q4310.0 -179 4365.0 -219Q4402.0 -247 4402.0 -294Q4402.0 -326 4382.0 -347Q4361.0 -367 4288.0 -384Q3948.0 -459 3857.0 -521Q3731.0 -607 3731.0 -760Q3731.0 -898 3840.0 -992.0Q3949.0 -1086 4178.0 -1086Q4396.0 -1086 4502.0 -1015.0Q4608.0 -944 4648.0 -805L4383.0 -756Q4366.0 -818 4318.5 -851.0Q4271.0 -884 4183.0 -884Q4072.0 -884 4024.0 -853Q3992.0 -831 3992.0 -796Q3992.0 -766 4020.0 -745Q4058.0 -717 4282.5 -666.0Q4507.0 -615 4596.0 -541Q4684.0 -466 4684.0 -332Q4684.0 -186 4562.0 -81.0Q4440.0 24 4201.0 24Q3984.0 24 3857.5 -64.0Q3731.0 -152 3692.0 -303ZM4930.0 -1206V-1466H5211.0V-1206ZM4930.0 0V-1062H5211.0V0ZM5434.0 -546Q5434.0 -686 5503.0 -817.0Q5572.0 -948 5698.5 -1017.0Q5825.0 -1086 5981.0 -1086Q6222.0 -1086 6376.0 -929.5Q6530.0 -773 6530.0 -534Q6530.0 -293 6374.5 -134.5Q6219.0 24 5983.0 24Q5837.0 24 5704.5 -42.0Q5572.0 -108 5503.0 -235.5Q5434.0 -363 5434.0 -546ZM5722.0 -531Q5722.0 -373 5797.0 -289.0Q5872.0 -205 5982.0 -205Q6092.0 -205 6166.5 -289.0Q6241.0 -373 6241.0 -533Q6241.0 -689 6166.5 -773.0Q6092.0 -857 5982.0 -857Q5872.0 -857 5797.0 -773.0Q5722.0 -689 5722.0 -531ZM7716.0 0H7435.0V-542Q7435.0 -714 7417.0 -764.5Q7399.0 -815 7358.5 -843.0Q7318.0 -871 7261.0 -871Q7188.0 -871 7130.0 -831.0Q7072.0 -791 7050.5 -725.0Q7029.0 -659 7029.0 -481V0H6748.0V-1062H7009.0V-906Q7148.0 -1086 7359.0 -1086Q7452.0 -1086 7529.0 -1052.5Q7606.0 -1019 7645.5 -967.0Q7685.0 -915 7700.5 -849.0Q7716.0 -783 7716.0 -660Z"
          />
        </g></svg
      ><b style="font-size: 20px">Arm</b><span id="c-wifi" class="chip">Wi-Fi</span
      ><span id="c-pca" class="chip">Servo board</span> <span id="c-cam" class="chip">Camera</span
      ><span id="c-fw" class="chip"></span>
    </header>
    <main>
      <section>
        <div class="card">
          <div id="camwrap" style="position: relative">
            <img id="cam" alt="camera" crossorigin="anonymous" style="cursor: crosshair" /><canvas
              id="ov"
              style="position: absolute; left: 0; top: 0; width: 100%; height: 100%; pointer-events: none"
            ></canvas>
          </div>
          <div class="row" style="margin-top: 8px">
            <button class="alt sm" onclick="snap()">Save photo</button>
            <label
              >Size
              <select id="fs" onchange="camSet()">
                <option value="qvga">320x240</option>
                <option value="vga">640x480</option>
                <option value="svga">800x600</option>
                <option value="xga">1024x768</option>
              </select></label
            >
            <label><input type="checkbox" id="vf" onchange="camSet()" /> Flip</label
            ><label><input type="checkbox" id="hm" onchange="camSet()" /> Mirror</label>
            <label>Quality <input type="number" id="q" min="10" max="40" onchange="camSet()" /></label>
          </div>
          <div class="row" style="margin-top: 8px">
            <button id="lt" class="alt" onclick="api('/light?on=' + (S && S.light.on ? 0 : 1))">
              Light off
            </button>
            <input
              type="color"
              id="lc"
              value="#ffffff"
              onchange="api('/light?on=1&c=' + this.value.slice(1))"
              style="width: 44px; height: 34px; border: 0; background: none"
            />
            <label style="flex: 1"
              >Brightness<input
                type="range"
                id="lv"
                min="1"
                max="255"
                onchange="api('/light?on=1&lv=' + this.value)"
            /></label>
            <span class="dim"><kbd>L</kbd></span>
          </div>
        </div>
        <div class="card" style="margin-top: 14px">
          <h3>Follow and catch</h3>
          <p class="dim">
            1. Click the object in the camera picture to pick its colour (a bright, plain colour works best).
            2. Follow keeps it in view. 3. For Catch, first hold the object between the open jaws and press
            Teach grab spot, and use Test forward to check the arm reaches towards it (tick Swap forward if it
            pulls back). Light things only, close to the base.
          </p>
          <div class="row">
            <span
              id="sw"
              style="
                width: 26px;
                height: 26px;
                border-radius: 6px;
                border: 1px solid var(--line);
                background: #000;
              "
            ></span>
            <button id="fb" class="alt" onclick="trk.toggle('follow')">Follow: off</button
            ><button id="cb" class="alt" onclick="trk.toggle('catch')">Catch it</button>
            <button
              class="alt"
              onclick="
                trk.halt();
                api('/hold');
              "
            >
              Stop</button
            ><span id="ts" class="dim"></span>
          </div>
          <div class="row" style="margin-top: 8px">
            <label
              >Colour match <input type="range" id="tol" min="6" max="60" value="18" onchange="trk.save()"
            /></label>
            <label><input type="checkbox" id="fx" onchange="trk.save()" /> Swap left/right</label
            ><label><input type="checkbox" id="fy" onchange="trk.save()" /> Swap up/down</label>
          </div>
          <div class="row" style="margin-top: 8px">
            <button class="alt sm" onclick="trk.teach()">Teach grab spot</button
            ><button
              class="alt sm"
              onclick="
                trk.halt();
                trk.fwd(1);
              "
            >
              Test forward
            </button>
            <button
              class="alt sm"
              onclick="
                trk.halt();
                trk.fwd(-1);
              "
            >
              Test back</button
            ><label><input type="checkbox" id="ff" onchange="trk.save()" /> Swap forward</label>
          </div>
        </div>
        <div class="card" style="margin-top: 14px">
          <h3>Poses</h3>
          <div class="row">
            <button onclick="api('/seq?op=add&pause=' + gv('pause'))">Add current pose</button>
            <label
              >Pause after (ms) <input type="number" id="pause" value="500" min="0" max="60000" step="100"
            /></label>
          </div>
          <div class="tw">
            <table style="margin-top: 8px">
              <thead>
                <tr>
                  <th>#</th>
                  <th>Base</th>
                  <th>Shoulder</th>
                  <th>Elbow</th>
                  <th>Wrist</th>
                  <th>Grip</th>
                  <th>Pause</th>
                  <th></th>
                </tr>
              </thead>
              <tbody id="poses"></tbody>
            </table>
          </div>
          <div class="row" style="margin-top: 8px">
            <button onclick="api('/seq?op=play&loop=0')">Play</button
            ><button onclick="api('/seq?op=play&loop=1')">Play in a loop</button>
            <button class="alt" onclick="api('/seq?op=stop')">Stop</button
            ><button class="alt" onclick="if (confirmClear()) api('/seq?op=clear');">Clear all</button
            ><span id="playing" class="dim"></span>
          </div>
        </div>
      </section>
      <section>
        <div class="card">
          <h3>Move</h3>
          <div id="joints"></div>
          <div class="row" style="margin-top: 8px">
            <button onclick="api('/home')">Rest</button
            ><button class="alt" onclick="api('/act?name=ready')">Ready</button
            ><button class="alt" onclick="api('/center')">All to 90&deg;</button>
            <button class="alt" onclick="api('/hold')">Hold here</button
            ><button class="red" onclick="api('/relax')">Relax all</button>
          </div>
          <div class="row" style="margin-top: 10px">
            <label style="flex: 1"
              >Speed <span id="spv"></span>&deg;/s<input
                type="range"
                id="sp"
                min="10"
                max="240"
                oninput="$('spv').textContent = this.value"
                onchange="api('/motion?speed=' + this.value)"
            /></label>
            <label style="flex: 1"
              >Softness <span id="acv"></span
              ><input
                type="range"
                id="ac"
                min="60"
                max="1500"
                step="20"
                oninput="$('acv').textContent = this.value"
                onchange="api('/motion?accel=' + this.value)"
            /></label>
          </div>
          <p class="dim">
            Keys: <kbd>Q</kbd>/<kbd>A</kbd> base, <kbd>W</kbd>/<kbd>S</kbd> shoulder, <kbd>E</kbd>/<kbd
              >D</kbd
            >
            elbow, <kbd>R</kbd>/<kbd>F</kbd> wrist, <kbd>T</kbd>/<kbd>G</kbd> gripper, <kbd>H</kbd> rest,
            <kbd>L</kbd> light, <kbd>Space</kbd> hold. Softness: lower is gentler starts and stops.
          </p>
        </div>
        <div class="card" style="margin-top: 14px">
          <h3>Moves</h3>
          <div class="row" id="acts"></div>
          <div class="row" style="margin-top: 8px">
            <label><input type="checkbox" id="actloop" /> Repeat</label
            ><button class="alt sm" onclick="api('/seq?op=stop')">Stop</button>
            <span class="dim"
              >Each move lifts to Ready (arm joints at 90&deg;, gripper closed), plays, then goes back to
              Rest.</span
            >
          </div>
        </div>
        <div class="card" style="margin-top: 14px">
          <h3>Rest position and limits</h3>
          <p class="dim">
            Rest is where the arm sits on the desk: it goes there when it powers on, one servo after another,
            and after every move. Limits stop a joint before it hits something. Saved on the arm. Until you
            set them every joint stays between 45&deg; and 135&deg;.
          </p>
          <div class="row">
            <button id="tm" class="alt" onclick="api('/test?on=' + (S && S.test ? 0 : 1))">
              Test limits: off
            </button>
          </div>
          <p id="tmh" class="dim" style="display: none; color: #ffcf6b">
            Test limits is ON: the joints can go 0 to 180&deg;, slowly (15&deg;/s). Use +1 / -1 and stop as
            soon as a joint touches something or the servo starts to buzz, back off 2 to 3&deg;, then press
            Min here or Max here. Turn it off when done.
          </p>
          <div class="tw">
            <table>
              <thead>
                <tr>
                  <th></th>
                  <th>Rest</th>
                  <th>Min</th>
                  <th>Max</th>
                  <th></th>
                </tr>
              </thead>
              <tbody id="cfg"></tbody>
            </table>
          </div>
          <label style="display: block; margin-top: 8px"
            ><input type="checkbox" id="gmax" onchange="api('/motion?gmax=' + (this.checked ? 1 : 0))" />
            Gripper opens towards Max</label
          >
        </div>
      </section>
    </main>
    <div id="msg"></div>
    <script>
      const N = ['Base', 'Shoulder', 'Elbow', 'Wrist', 'Gripper'],
        K = 'qwertasdfg';
      let S = null,
        drag = -1,
        tq = {},
        built = false,
        miss = 0,
        T = {},
        grace = {},
        posesKey = '';
      const $ = (id) => document.getElementById(id),
        gv = (id) => $(id).value;
      function toast(t) {
        const m = $('msg');
        m.textContent = t;
        m.style.display = 'block';
        clearTimeout(m.t);
        m.t = setTimeout(() => (m.style.display = 'none'), 2200);
      }
      function get(u, ms) {
        const c = new AbortController(),
          t = setTimeout(() => c.abort(), ms || 2500);
        return fetch(u, { cache: 'no-store', signal: c.signal, headers: { 'X-Arm': '1' } }).finally(() =>
          clearTimeout(t),
        );
      }
      // a control the user touched in the last moment is not overwritten by the regular refresh (phones do not always focus it)
      ['pointerdown', 'input', 'change'].forEach((ev) =>
        document.addEventListener(
          ev,
          (e) => {
            if (e.target && e.target.id) T[e.target.id] = Date.now();
          },
          true,
        ),
      );
      let held = '';
      document.addEventListener(
        'pointerdown',
        (e) => {
          held = (e.target && e.target.id) || '';
        },
        true,
      );
      const mine = (id) =>
        held === id || document.activeElement === $(id) || Date.now() - (T[id] || 0) < 1500;
      addEventListener('pointerup', () => {
        held = '';
        if (drag >= 0) {
          grace[drag] = Date.now() + 500;
          drag = -1;
        }
      });
      addEventListener('pointercancel', () => {
        held = '';
        if (drag >= 0) {
          grace[drag] = Date.now() + 500;
          drag = -1;
        }
      });
      const HANDS = ['/set', '/home', '/center', '/hold', '/relax', '/seq', '/act', '/grip', '/test'];
      function api(p) {
        if (trk.mode != 'off' && HANDS.some((h) => p.startsWith(h))) trk.halt();
        return get(p + (p.includes('?') ? '&' : '?') + 't=' + Date.now())
          .then((r) => r.json())
          .then((j) => {
            if (j && j.err) toast(j.err);
            poll();
            return j;
          })
          .catch(() => toast('No answer from the arm'));
      }
      function confirmClear() {
        return confirm('Delete all saved poses?');
      }
      function send(i, a) {
        if (trk.mode != 'off') trk.halt();
        const now = Date.now();
        if (tq[i] && now - tq[i].t < 60) {
          clearTimeout(tq[i].h);
          tq[i].h = setTimeout(() => send(i, a), 60);
          return;
        }
        tq[i] = { t: now };
        get('/set?j=' + i + '&a=' + a + '&t=' + now, 1500).catch(() => {});
      }
      function build() {
        let h = '',
          c = '';
        N.forEach((n, i) => {
          h += `<div class="joint" id="j${i}"><span class="n">${n}</span><input type="range" id="r${i}" min="0" max="180" step="0.5"
 oninput="send(${i},this.value);$('v${i}').textContent=(+this.value).toFixed(1)+'°'" onpointerdown="drag=${i}"><span class="v" id="v${i}"></span>
 <div class="ctl"><button class="alt sm" onclick="nudge(${i},-5)">-5</button><button class="alt sm" onclick="nudge(${i},-1)">-1</button><button class="alt sm" onclick="nudge(${i},1)">+1</button>
 <button class="alt sm" onclick="nudge(${i},5)">+5</button>${i == 4 ? '<button class="sm" onclick="api(\'/grip?open=1\')">Open</button><button class="sm" onclick="api(\'/grip?open=0\')">Close</button>' : ''}
 <button class="alt sm" onclick="api('/cfg?j=${i}&here=1')">Use as rest</button></div></div>`;
          c += `<tr><td>${n}</td><td><input type="number" id="h${i}" step="0.5"></td><td><input type="number" id="mn${i}" step="0.5"></td><td><input type="number" id="mx${i}" step="0.5"></td>
 <td><button class="sm" onclick="api('/cfg?j=${i}&home='+gv('h${i}')+'&min='+gv('mn${i}')+'&max='+gv('mx${i}'))">Save</button>
 <button class="alt sm" onclick="api('/cfg?j=${i}&minhere=1')">Min here</button><button class="alt sm" onclick="api('/cfg?j=${i}&maxhere=1')">Max here</button></td></tr>`;
        });
        $('joints').innerHTML = h;
        $('cfg').innerHTML = c;
        built = true;
      }
      // quick taps add up: each one starts from the last target, not the current position
      function nudge(i, d) {
        if (!S) return;
        const a = S.j[i].t + d;
        S.j[i].t = a;
        api('/set?j=' + i + '&a=' + a);
      }
      function chip(id, ok, t) {
        const e = $(id);
        e.className = 'chip ' + (ok ? 'ok' : 'bad');
        e.textContent = t;
      }
      function render() {
        const s = S;
        chip(
          'c-wifi',
          miss < 3,
          miss >= 3
            ? 'No answer from the arm'
            : (s.ap ? 'Hotspot ' : 'Wi-Fi ') + s.ip + (s.ap ? '' : ' ' + s.rssi + ' dBm'),
        );
        chip(
          'c-pca',
          s.pca,
          s.pca ? 'Servo board OK' : 'Servo board not found (I2C: ' + (s.i2c || 'nothing') + ')',
        );
        chip('c-cam', s.cam, s.cam ? 'Camera OK' : 'No camera');
        $('c-fw').textContent = s.ota >= 0 ? 'Updating ' + s.ota + '%' : 'v' + s.fw;
        s.j.forEach((j, i) => {
          const r = $('r' + i);
          r.min = s.test ? 0 : j.mn;
          r.max = s.test ? 180 : j.mx;
          if (drag != i && Date.now() > (grace[i] || 0)) {
            r.value = j.t;
            $('v' + i).textContent = j.p.toFixed(1) + '°';
          }
          $('j' + i).classList.toggle('off', !j.on);
          const a = document.activeElement;
          [
            ['h', j.h],
            ['mn', j.mn],
            ['mx', j.mx],
          ].forEach(([k, v]) => {
            const e = $(k + i);
            if (e !== a) e.value = v;
          });
        });
        if (!mine('sp')) {
          $('sp').value = s.speed;
          $('spv').textContent = s.speed;
        }
        if (!mine('ac')) {
          $('ac').value = s.accel;
          $('acv').textContent = s.accel;
        }
        $('gmax').checked = !!s.gmax;
        const tm = $('tm');
        tm.textContent = 'Test limits: ' + (s.test ? 'ON' : 'off');
        tm.className = s.test ? 'red' : 'alt';
        $('tmh').style.display = s.test ? 'block' : 'none';
        const lt = $('lt');
        lt.textContent = s.light.on ? 'Light on' : 'Light off';
        lt.className = s.light.on ? '' : 'alt';
        if (!mine('lc')) $('lc').value = s.light.c;
        if (!mine('lv')) $('lv').value = s.light.lv;
        if (!mine('q') && !mine('fs') && !mine('vf') && !mine('hm')) {
          $('fs').value = s.camcfg.fs;
          $('vf').checked = !!s.camcfg.vf;
          $('hm').checked = !!s.camcfg.hm;
          $('q').value = s.camcfg.q;
        }
        const ps = s.play && s.act == 'poses' ? s.step : -1,
          pk = JSON.stringify([s.poses, ps]);
        if (pk != posesKey) {
          posesKey = pk;
          $('poses').innerHTML =
            s.poses
              .map(
                (p, k) => `<tr${ps == k ? ' style="background:#1d3a57"' : ''}><td>${k + 1}</td>${p
                  .slice(0, 5)
                  .map((v) => '<td>' + v.toFixed(1) + '</td>')
                  .join('')}<td>${p[5]}</td>
  <td><button class="sm" onclick="api('/seq?op=go&i=${k}')">Go</button> <button class="alt sm" onclick="api('/seq?op=del&i=${k}')">x</button></td></tr>`,
              )
              .join('') ||
            '<tr><td colspan="8" class="dim">No poses yet: move the arm, then "Add current pose".</td></tr>';
        }
        $('playing').textContent =
          s.play && s.act == 'poses' ? 'Playing pose ' + (s.step + 1) + (s.loop ? ' (loop)' : '') : '';
        if (!$('acts').children.length)
          $('acts').innerHTML = s.acts
            .filter(([n]) => n != 'ready')
            .map(
              ([n, l]) =>
                `<button id="a-${n}" onclick="api('/act?name=${n}&loop='+($('actloop').checked?1:0))">${l}</button>`,
            )
            .join('');
        s.acts
          .filter(([n]) => n != 'ready')
          .forEach(([n]) => {
            $('a-' + n).className = s.play && s.act == n ? 'red' : '';
          });
      }
      let busy = false,
        stateAt = 0;
      function poll() {
        if (busy) return;
        busy = true;
        const at = Date.now();
        get('/state?t=' + Date.now(), 2000)
          .then((r) => r.json())
          .then((s) => {
            S = s;
            stateAt = at;
            miss = 0;
            if (!built) build();
            render();
          })
          .catch(() => {
            if (++miss >= 3 && S) render();
          })
          .finally(() => (busy = false));
      }
      function camSet() {
        api(
          '/cam?fs=' +
            gv('fs') +
            '&vf=' +
            ($('vf').checked ? 1 : 0) +
            '&hm=' +
            ($('hm').checked ? 1 : 0) +
            '&q=' +
            gv('q'),
        );
      }
      function snap() {
        const im = $('cam');
        if (!im.naturalWidth) {
          toast('Camera picture not ready');
          return;
        }
        const c = document.createElement('canvas');
        c.width = im.naturalWidth;
        c.height = im.naturalHeight;
        try {
          c.getContext('2d').drawImage(im, 0, 0);
          c.toBlob(
            (b) => {
              const a = document.createElement('a');
              a.href = URL.createObjectURL(b);
              a.download = 'arm-' + Date.now() + '.jpg';
              a.click();
              setTimeout(() => URL.revokeObjectURL(a.href), 4000);
            },
            'image/jpeg',
            0.92,
          );
        } catch (e) {
          window.open('/capture?t=' + Date.now(), '_blank');
        }
      }
      document.addEventListener('keydown', (e) => {
        if (
          e.ctrlKey ||
          e.metaKey ||
          e.altKey ||
          e.target.tagName == 'INPUT' ||
          e.target.tagName == 'SELECT' ||
          !S
        )
          return;
        const k = e.key.toLowerCase();
        if (k == ' ') {
          e.preventDefault();
          api('/hold');
          return;
        }
        if (k == 'h') {
          api('/home');
          return;
        }
        if (k == 'l') {
          api('/light?on=' + (S.light.on ? 0 : 1));
          return;
        }
        const x = K.indexOf(k);
        if (x < 0) return;
        const i = x % 5,
          d = (x < 5 ? 1 : -1) * (e.shiftKey ? 5 : 2);
        nudge(i, d);
      });
      $('cam').crossOrigin = 'anonymous';
      $('cam').src = 'http://' + location.hostname + ':81/stream';
      $('cam').onerror = () =>
        setTimeout(() => {
          $('cam').src = 'http://' + location.hostname + ':81/stream?' + Date.now();
        }, 2000);

      // ---- follow and catch: the page looks at the camera picture itself, the arm only gets small moves
      const trk = {
        mode: 'off',
        pick: null,
        goal: null,
        b: null,
        lost: 0,
        ok: 0,
        steps: 0,
        busy: false,
        tm: [],
        lifting: false,
        liftAt: 0,
        waitUntil: 0,
        gen: 0,
        ow: 0,
        oh: 0,
        later(f, ms) {
          this.tm.push(setTimeout(f, ms));
        },
        call(p) {
          return get(p + (p.includes('?') ? '&' : '?') + 't=' + Date.now(), 2000)
            .then((r) => r.json())
            .catch(() => ({}));
        },
        halt(t) {
          this.gen++;
          this.tm.forEach(clearTimeout);
          this.tm = [];
          this.mode = 'off';
          this.lifting = false;
          this.waitUntil = 0;
          this.ui();
          this.status(t || '');
        },
        ui() {
          $('fb').textContent = 'Follow: ' + (this.mode == 'follow' ? 'on' : 'off');
          $('fb').className = this.mode == 'follow' ? '' : 'alt';
          $('cb').className = this.mode == 'catch' ? 'red' : 'alt';
        },
        pc: Object.assign(document.createElement('canvas'), { width: 96, height: 72 }),
        load() {
          try {
            const c = JSON.parse(localStorage.armTrk || '{}');
            this.pick = c.pick || null;
            this.goal = c.goal || null;
            ['fx', 'fy', 'ff'].forEach((k) => ($(k).checked = !!c[k]));
            if (c.tol) $('tol').value = c.tol;
          } catch (e) {}
          this.swatch();
        },
        save() {
          localStorage.armTrk = JSON.stringify({
            pick: this.pick,
            goal: this.goal,
            tol: +$('tol').value,
            fx: $('fx').checked,
            fy: $('fy').checked,
            ff: $('ff').checked,
          });
        },
        swatch() {
          $('sw').style.background = this.pick ? `rgb(${this.pick.r},${this.pick.g},${this.pick.b})` : '#000';
        },
        hsv(r, g, b) {
          const mx = Math.max(r, g, b),
            mn = Math.min(r, g, b),
            d = mx - mn;
          let h = 0;
          if (d) {
            h = mx == r ? ((g - b) / d) % 6 : mx == g ? (b - r) / d + 2 : (r - g) / d + 4;
            h *= 60;
            if (h < 0) h += 360;
          }
          return [h, mx ? d / mx : 0, mx / 255];
        },
        frame() {
          const im = $('cam');
          if (!im.naturalWidth) return null;
          const x = this.pc.getContext('2d', { willReadFrequently: true });
          try {
            x.drawImage(im, 0, 0, 96, 72);
            return x.getImageData(0, 0, 96, 72).data;
          } catch (e) {
            return null;
          }
        },
        click(e) {
          const im = $('cam'),
            r = im.getBoundingClientRect(),
            d = this.frame();
          if (!d) {
            toast('Camera picture not ready');
            return;
          }
          const px = Math.floor(((e.clientX - r.left) / r.width) * 96),
            py = Math.floor(((e.clientY - r.top) / r.height) * 72);
          let R = 0,
            G = 0,
            B = 0,
            n = 0;
          for (let y = py - 1; y <= py + 1; y++)
            for (let x = px - 1; x <= px + 1; x++) {
              if (x < 0 || y < 0 || x > 95 || y > 71) continue;
              const i = (y * 96 + x) * 4;
              R += d[i];
              G += d[i + 1];
              B += d[i + 2];
              n++;
            }
          this.pick = { r: (R / n) | 0, g: (G / n) | 0, b: (B / n) | 0 };
          this.save();
          this.swatch();
          toast('Colour picked');
        },
        find() {
          const d = this.frame();
          if (!d || !this.pick) return null;
          const p = this.pick,
            [ph, ps, pv] = this.hsv(p.r, p.g, p.b),
            tol = +$('tol').value;
          let n = 0,
            sx = 0,
            sy = 0,
            x0 = 96,
            y0 = 72,
            x1 = 0,
            y1 = 0;
          for (let y = 0; y < 72; y++)
            for (let x = 0; x < 96; x++) {
              const i = (y * 96 + x) * 4,
                r = d[i],
                g = d[i + 1],
                b = d[i + 2];
              let m;
              if (ps < 0.25) m = Math.abs(r - p.r) + Math.abs(g - p.g) + Math.abs(b - p.b) < tol * 3;
              else {
                const [h, s2, v] = this.hsv(r, g, b);
                const dh = Math.min(Math.abs(h - ph), 360 - Math.abs(h - ph));
                m = dh < tol && s2 > Math.max(0.2, ps * 0.5) && v > 0.12;
              }
              if (m) {
                n++;
                sx += x;
                sy += y;
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
              }
            }
          if (n < 20) return null;
          return {
            x: sx / n / 96,
            y: sy / n / 72,
            a: n / (96 * 72),
            box: [x0 / 96, y0 / 72, (x1 + 1) / 96, (y1 + 1) / 72],
          };
        },
        draw() {
          const c = $('ov'),
            im = $('cam');
          if (im.clientWidth != this.ow || im.clientHeight != this.oh) {
            this.ow = c.width = im.clientWidth;
            this.oh = c.height = im.clientHeight;
          }
          const x = c.getContext('2d');
          x.clearRect(0, 0, c.width, c.height);
          const g = this.goal || { x: 0.5, y: 0.5 };
          x.strokeStyle = '#ffcf6b';
          x.lineWidth = 2;
          x.beginPath();
          x.arc(g.x * c.width, g.y * c.height, 10, 0, 7);
          x.stroke();
          if (this.b) {
            const [a, b, e, f] = this.b.box;
            x.strokeStyle = this.mode == 'off' ? '#4C96D7' : '#8fe3a1';
            x.strokeRect(a * c.width, b * c.height, (e - a) * c.width, (f - b) * c.height);
          }
        },
        status(t) {
          $('ts').textContent = t;
        },
        async toggle(m) {
          if (m == 'off' || this.mode == m) {
            this.halt();
            return;
          }
          if (!this.pick) {
            toast('Click the object in the picture first');
            return;
          }
          if (m == 'catch' && !this.goal) {
            toast('Teach the grab spot first');
            return;
          }
          if (S && S.test) {
            toast('Turn off Test limits first');
            return;
          }
          this.halt();
          const g = this.gen;
          this.mode = m;
          this.steps = 0;
          this.ok = 0;
          this.lost = 0;
          this.phase = 'seek';
          this.lifting = true;
          this.liftAt = Infinity;
          this.ui();
          const r = await this.call('/act?name=ready');
          if (this.gen != g) return;
          if (!r.ok) {
            this.halt(r.err || 'The arm did not answer');
            return;
          }
          this.liftAt = Date.now();
          this.status('Lifting to Ready');
        },
        teach() {
          if (!this.b) {
            toast('I cannot see the object');
            return;
          }
          this.goal = { x: this.b.x, y: this.b.y, a: this.b.a };
          this.save();
          toast('Grab spot saved');
        },
        fwd(k) {
          const f = $('ff').checked ? -1 : 1,
            v = Math.max(-10, Math.min(10, -3 * k * f));
          this.call(`/jog?s=${v}&e=${v}`).then((r) => {
            if (r.err) toast(r.err);
          });
        },
        jog(q) {
          this.busy = true;
          return get('/jog?' + q + '&t=' + Date.now(), 1500)
            .catch(() => {})
            .finally(() => (this.busy = false));
        },
        async tick() {
          if (this.mode == 'off' && !this.pick) return;
          this.b = this.find();
          this.draw();
          if (this.mode == 'off' || this.busy) return;
          if (Date.now() < this.waitUntil) return;
          if (this.lifting) {
            if (!S || stateAt <= this.liftAt || S.play) return;
            this.lifting = false; // a reading taken after the command says Ready is done
            if (this.mode == 'catch') {
              this.call('/grip?open=1');
              this.waitUntil = Date.now() + 700;
            }
            this.status(this.mode == 'follow' ? 'Following' : 'Looking for it');
            return;
          }
          if (!this.b) {
            if (++this.lost > 8) this.status('Lost it: hold the object in view');
            return;
          }
          this.lost = 0;
          const g = this.goal || { x: 0.5, y: 0.5, a: 0.08 },
            ex = this.b.x - g.x,
            ey = this.b.y - g.y,
            sx = $('fx').checked ? -1 : 1,
            sy = $('fy').checked ? -1 : 1,
            f = $('ff').checked ? -1 : 1;
          const cl = (v, m) => Math.max(-m, Math.min(m, v)),
            q = [];
          if (Math.abs(ex) > 0.04) q.push('b=' + (cl(-ex * 14, 3) * sx).toFixed(1));
          if (Math.abs(ey) > 0.04) q.push('w=' + (cl(ey * 14, 3) * sy).toFixed(1));
          const centred = Math.abs(ex) < 0.07 && Math.abs(ey) < 0.07;
          if (this.mode == 'catch') {
            if (this.phase == 'seek') {
              this.ok = centred ? this.ok + 1 : 0;
              if (this.ok > 3) {
                this.phase = 'reach';
                this.status('Reaching');
              }
            } else if (this.phase == 'reach') {
              if (this.b.a >= g.a * 0.9 && centred) {
                this.phase = 'grab';
                this.status('Grabbing');
                this.call('/grip?open=0');
                this.later(() => {
                  this.phase = 'lift';
                  this.status('Lifting');
                  this.fwd(-3);
                  this.later(() => this.fwd(-3), 500);
                  this.later(() => this.halt('Caught it'), 1800);
                }, 1200);
                return;
              }
              if (++this.steps > 45) {
                this.halt('Could not reach it: back to Ready');
                this.call('/act?name=ready');
                return;
              }
              q.push('s=' + -1.2 * f, 'e=' + -1.2 * f);
            } else return;
          }
          if (q.length) this.jog(q.join('&'));
        },
      };
      $('cam').addEventListener('click', (e) => trk.click(e));
      trk.load();
      setInterval(() => trk.tick(), 120);
      poll();
      setInterval(poll, 300);
    </script>
  </body>
</html>)HTML";
