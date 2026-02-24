import java.util.Random;

public class main {

    public static void main(String[] args) {

        Random rand = new Random();
        Station station = new Station();
    
        // create vehicle threads 
        int numberOfVehicles = 5;
        Vehicle[] spaceVehicles = new Vehicle[numberOfVehicles];
        for (int i = 0; i < numberOfVehicles; i++){
            int nitrogen = rand.nextInt(10);
            int quantum = rand.nextInt(10);
            spaceVehicles[i] = new Vehicle(nitrogen, quantum, i, station);
            System.out.println("Vehicle " + i + " has nitrogen capacity " + nitrogen + " quantum capacity " + quantum );
            spaceVehicles[i].start();
        } 
        // create supply vehicle threads
        int numberOfSupplyVehicles = 2;
        SupplyVehicle[] supplyVehicles = new SupplyVehicle[numberOfSupplyVehicles];
        for (int i = 0; i < numberOfSupplyVehicles; i++){
            int nitrogen = rand.nextInt(10);
            int quantum = rand.nextInt(10);
            supplyVehicles[i] = new SupplyVehicle(nitrogen, quantum, i, station);
            supplyVehicles[i].start();
        } 

        for (int i = 0; i < numberOfVehicles; i++) {
            try {
                spaceVehicles[i].join();
            } catch (InterruptedException e) {}
        }
        for (int i = 0; i < numberOfSupplyVehicles; i++) {
            try {
                supplyVehicles[i].join();
            } catch (InterruptedException e) {}
        }
        System.out.println("All the vehicles haves tanked and the program is finished." );

    }

}
