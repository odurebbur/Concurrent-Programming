import java.util.Random;
import java.util.concurrent.atomic.AtomicInteger;


public class Vehicle extends Thread {
    private Station station;
    public int nitrogenCapacity;
    public int quantumCapacity;
    public int id;

    // shared counter to keep track of active vehicle threads
    private static AtomicInteger activeVehicles = new AtomicInteger(0); 

    public Vehicle(int nitrogenCapacity, int quantumCapacity, int id, Station station) {
        this.nitrogenCapacity = nitrogenCapacity;
        this.quantumCapacity = quantumCapacity;
        this.id = id;
        this.station = station;
    }

    @Override
    public void run() {
        Random rand = new Random();
        int noOfVisitations = 5;

        activeVehicles.incrementAndGet();

        // each vehicle visits the station given amount of times
        while (noOfVisitations > 0) {
             // sleep for a random amount of time 
             try {
                Thread.sleep(rand.nextInt(10000) + 10000);  // Out in space 10-20 secs
            } catch (InterruptedException e) {}
            station.getFuel(nitrogenCapacity, quantumCapacity, id);
            noOfVisitations--;
        }    

        activeVehicles.decrementAndGet();
    }
    public static boolean runningVehicles() {
        return activeVehicles.get() > 0;
    }
}


