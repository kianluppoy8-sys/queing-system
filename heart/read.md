<!DOCTYPE html>
<html>
<head>
    <title>Registrar & Cashier Staff Queue Panel</title>
    <style>
        * {
            box-sizing: border-box;
            font-family: Arial, sans-serif;
        }
        body {
            text-align: center;
            padding: 30px;
            background-color: #f0f4f8;
        }
        h2 {
            color: #222;
        }
        /* NOW SERVING BOX */
        .serving-box {
            background-color: #2c3e50;
            color: white;
            padding: 25px;
            border-radius: 12px;
            font-size: 32px;
            font-weight: bold;
            margin: 20px auto;
            max-width: 600px;
        }
        /* NEXT BUTTON */
        #nextBtn {
            background-color: #e74c3c;
            color: white;
            font-size: 26px;
            font-weight: bold;
            padding: 16px 32px;
            border: none;
            border-radius: 10px;
            cursor: pointer;
            margin-bottom: 30px;
        }
        .tab-buttons button {
            font-size: 20px;
            padding: 12px 24px;
            margin: 0 8px;
            border: none;
            border-radius: 8px;
            cursor: pointer;
        }
        #regTab {
            background-color: #3498db;
            color: white;
        }
        #cashTab {
            background-color: #27ae60;
            color: white;
        }
        .columns-container {
            display: flex;
            gap: 20px;
            justify-content: center;
            margin-top: 25px;
        }
        .queue-column {
            width: 45%;
            background: white;
            padding: 20px;
            border-radius: 10px;
            box-shadow: 0 2px 8px #00000020;
        }
        .queue-column h3 {
            margin-top: 0;
        }
        ul {
            text-align: left;
            font-size: 20px;
        }
        .hide {
            display: none;
        }
    </style>
</head>
<body>
    <h2> Registrar & Cashier Staff Panel</h2>

    <!-- NOW SERVING -->
    <div class="serving-box">
        NOW SERVING: <span id="serving">None</span>
    </div>

    <!-- NEXT STUDENT BUTTON -->
    <button id="nextBtn" onclick="nextStudent()">NEXT STUDENT</button>

    <!-- TAB SWITCH BUTTONS -->
    <div class="tab-buttons">
        <button id="regTab" onclick="showRegistrar()">Registrar View</button>
        <button id="cashTab" onclick="showCashier()">Cashier View</button>
    </div>

    <!-- QUEUE LIST COLUMNS -->
    <div class="columns-container" id="registrarQueue">
        <div class="queue-column">
            <h3> Registrar Queue</h3>
            <ul>
                <li>D001</li>
                <li>D002</li>
                <li>D003</li>
                <li>D004</li>
                <li>D005</li>
            </ul>
        </div>
        <div class="queue-column">
            <h3> Cashier Queue</h3>
            <ul>
                <li>F001</li>
                <li>F002</li>
                <li>F003</li>
                <li>F004</li>
                <li>F005</li>
            </ul>
        </div>
    </div>

    <div class="columns-container hide" id="cashierQueue">
        <div class="queue-column">
            <h3> Cashier Queue Only</h3>
            <ul>
                <li>F001</li>
                <li>F002</li>
                <li>F003</li>
                <li>F004</li>
                <li>F005</li>
                <li>F006</li>
                <li>F007</li>
            </ul>
        </div>
    </div>

<script>
    let ticketList = ["D001", "D002", "D003", "D004", "D005"];
    let currentIndex = 0;

    function nextStudent() {
        if(currentIndex < ticketList.length){
            document.getElementById("serving").innerHTML = ticketList[currentIndex];
            currentIndex++;
        } else {
            document.getElementById("serving").innerHTML = "Queue Finished!";
        }
    }

    function showRegistrar() {
        document.getElementById("registrarQueue").style.display = "flex";
        document.getElementById("cashierQueue").style.display = "none";
    }

    function showCashier() {
        document.getElementById("registrarQueue").style.display = "none";
        document.getElementById("cashierQueue").style.display = "flex";
    }
</script>
</body>
</html> 