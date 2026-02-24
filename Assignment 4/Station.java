import java.util.Random;

public class Station {
    int V  = 3 ; // number of spots at the station 
    int N = 100; // nitrogen capacity (in liters)
    int Q = 100; // quantum fluid capacity (in liters)

    int nitrogen;
    int quantum;
    int availableSpaces;

    Station() {
        this.nitrogen = N;
        this.quantum = Q;
        this.availableSpaces = V;
    }

    public void getFuel(int nitrogenCapacity, int quantumCapacity, int id) {
        Random rand = new Random();
        synchronized(this) {
            if (availableSpaces == 0) {
                System.out.println("Vehicle " + id + " is waiting for an available space.");
            }
            if (nitrogen < nitrogenCapacity) {
                System.out.println("Vehicle " + id + " is waiting for nitrogen.");
            }
            if (quantum < quantumCapacity) {
                System.out.println("Vehicle " + id + " is waiting for quantum fluid.");
            }
            if (nitrogen < nitrogenCapacity && quantum < quantumCapacity) {
                System.out.println("Vehicle " + id + " is waiting for nitrogen and quantum fluid.");
            }
            while (availableSpaces == 0 || nitrogen < nitrogenCapacity || quantum < quantumCapacity) {
                try { 
                    wait(); }
                catch (InterruptedException e) {}
            }
            System.out.println("Vehicle " + id + " is refueling " + nitrogenCapacity + " liters of nitrogen and " + quantumCapacity + " liters of quantum fluid.");
            availableSpaces--;
            nitrogen -= nitrogenCapacity;
            quantum -= quantumCapacity;
            System.out.println("The station has " + nitrogen + " L of nitrogen and " + quantum + " L of quantum fluid.");
        }
        // simulate time it takes to refuel at the station
        try {Thread.sleep(2000);} 
            catch (InterruptedException e) {}
        synchronized(this) {
            availableSpaces++;
            notifyAll();
        }
    }

    public void depositFuel(int RNC, int RQC) {
        Random rand = new Random();
        synchronized(this) {
            while (nitrogen + RNC > N || quantum + RQC > Q) {
                try { 
                    System.out.println("Supply vehicle is waiting for space to refuel the space station.");
                    wait(); }
                catch (InterruptedException e) {}

            }
            System.out.println("The fuel tanker refilling the station...");
            try {Thread.sleep(4000);} // takes three seconds to refuel the station
                catch (InterruptedException e) {}
            nitrogen += RNC;
            quantum += RQC;
            System.out.println("The supply station has been refueled.");
            notifyAll();
        }
    }
}
