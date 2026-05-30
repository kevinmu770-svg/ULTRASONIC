<?php
include("db.php");
$select=mysqli_query($conn,"SELECT * FROM ultrasonic ORDER BY id DESC LIMIT 6");

if(mysqli_num_rows($select)>0){
?>
<!DOCTYPE html>
<html>
<head>
    <title>Ultrasonic Sensor Data & ESP32-CAM</title>

    <style>
      body{
   background-color: #4a91cf;
      }  
        .container{
            display:flex;
            width:100%;
            gap:20px;
        }

        .table-div{
            width:50%;
            padding:10px;
            border:10px solid #461919;
            background-color: #681a8c;
        }

        .camera-div{
            width:50%;
            padding:10px;
            border:10px solid #ccc;
            text-align:center;
            background-color: #04c37a;
        }

        table{
            width:100%;
            border-collapse:collapse;
        }

        table th, table td{
            border:1px solid black;
            padding:8px;
            text-align:center;
        }

        img{
            width:100%;
            max-height:500px;
        }
    </style>
</head>

<body>
<h1><p> IOT SMART SECURITY SYSTEM USING ESP32-CAM AND ULTRASONIC SENSOR</p></h1>    
<div class="container">
    <div class="table-div">
        <h2>Ultrasonic Sensor Data</h2>

        <table>
            <tr>
                <th>ID</th>
                <th>Distance</th>
                <th>TIME</th>
            </tr>

            <?php while($row=mysqli_fetch_array($select)){ ?>
            <tr>
                <td><?php echo $row['id']; ?></td>
                <td><?php echo $row['distance']; ?></td>
                <td><?php echo $row['time']; ?></td>
            </tr>
            <?php } ?>
        </table>
    </div>
    <div class="camera-div">
        <h2>ESP32-CAM Live Stream</h2>

        <img src="http://192.168.137.178:81/stream" alt="ESP32-CAM Stream">

    </div>

</div>

</body>
</html>

<?php
}else{
    echo "no data selected";
}
?>