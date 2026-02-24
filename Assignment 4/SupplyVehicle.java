import java.util.Random;

public class SupplyVehicle extends Thread {
    public int RNC = 50; // nitrogen cargo capacity 
    public int RQC = 50; // quantum fluid nitrogen capacity 

    private Station station;
    public int nitrogenCapacity;
    public int quantumCapacity;
    public int id;

    public SupplyVehicle(int nitrogenCapacity, int quantumCapacity, int id, Station station) {
        this.RNC = RNC;
        this.RQC = RQC;
        this.nitrogenCapacity = nitrogenCapacity;
        this.quantumCapacity = quantumCapacity;
        this.id = id;
        this.station = station;
    }


    @Override
    public void run() {
        int noOfVisitations = 3;
        Random rand = new Random();
        int randomTime = rand.nextInt(300000 - 20000) + 20000; // wait between 20s and 30s

        // each vehicle visits the station given amount of times
        for (int i = 0; i < noOfVisitations; i++) {
            // sleep for a random amount of time 
            try {
                Thread.sleep(randomTime);
            } catch (InterruptedException e) {}

            if(!Vehicle.runningVehicles()) {
                return;
            }

            station.depositFuel(RNC, RQC);
            station.getFuel(nitrogenCapacity, quantumCapacity, i);
        }  
    }
}