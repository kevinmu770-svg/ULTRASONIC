<?php

include("db.php");

$data = json_decode(file_get_contents("php://input"), true);

if($data){

    $distance = $data["distance"];

    $insert = mysqli_query($conn,
    "INSERT INTO ultrasonic(distance)
     VALUES('$distance')");

    if($insert){

        echo "Data Inserted";

    } else {

        echo mysqli_error($conn);
    }

} else {

    echo "No data retrieved";
}

?>