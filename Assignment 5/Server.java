import java.net.*;
import java.util.Map;
import java.util.Queue;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.ConcurrentLinkedQueue;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.io.*;

/* Server class that starts with an infinite while loop to always be prepared to accept new connections/
The server stores the connections that it has accepted into a queue. 
A hash map is used for the server to keep track of which client connection belongs to which ID, so that
the response is being sent to the correct client. A Handler class is used to seperate the client threads
Each handler thread is dedicated to a single client connection. The handler pops the two most recent connections
from the queue and pairs them together and then notifies the client of who their partner is. 
If there is an odd number of students, the final student is paired with themselves. 

 */

public class Server {
    // server creates a shared queue to handle incoming students that need a partner 
    private static Queue<Integer> incomingStudents;
    private static Map<Integer, Socket> idToSocket;
    public static volatile int connectedCount;
    public static int numberOfStudents = 5;

    public static void main( String[] args) throws IOException {
        incomingStudents = new ConcurrentLinkedQueue<>(); // thread safe queue
        idToSocket = new ConcurrentHashMap<>() ; // connect ID and socket
        int port = 4444;
        int IDCount = 0;
        ServerSocket serverSocket = null;
        
        try {
            if (args.length > 0) {
                numberOfStudents = Integer.parseInt(args[0]);
            }
        } catch (NumberFormatException e) {
            System.out.println("exception thrown for incompatible parameters");
            System.exit(1);
        }
        try {
            serverSocket = new ServerSocket(port);
        } catch (IOException e) {
            System.out.println("Cannot listen on port " + port);
            System.exit(1);
        }
        ExecutorService executor = Executors.newFixedThreadPool(numberOfStudents);
        while (IDCount <= numberOfStudents) {
            Socket socket = serverSocket.accept();

            executor.execute(new Handler(socket, IDCount));
            IDCount++;
        }
        serverSocket.close();
 
    }
    // each Handler thread dedicated to one client connection
    public static class Handler extends Thread {
        private Socket socket;
        private int studentID;
        Handler(Socket socket, int ID) throws IOException { // thread contstructor
            this.socket = socket;
            this.studentID = ID;
        }
        public void run() { // communicate with the client 
            synchronized(Server.class) {
                Server.connectedCount++;
            }
            incomingStudents.add(studentID); // put new student in ID queue 
            idToSocket.put(studentID, socket); //add the ID and socket mapping

            // need syncgronized access to prevent race conditions
            synchronized (incomingStudents) {
                while (incomingStudents.size() >=2 ) {
                    // do the pairing
                    Integer studentA = incomingStudents.poll();
                    Integer studentB = incomingStudents.poll();
    
                    Socket socketA = idToSocket.get(studentA);
                    Socket socketB = idToSocket.get(studentB);
    
                    // notify students of their partners
                    try {
                        PrintWriter outA = new PrintWriter(socketA.getOutputStream(), true);
                        PrintWriter outB = new PrintWriter(socketB.getOutputStream(), true);
    
                        // tell each student who their partners are 
                        outA.println("Student " + studentA + " is partnered with Student " + studentB);
                        outB.println("Student " + studentB + " is partnered with Student " + studentA);
                        socketA.close(); 
                        socketB.close();
                    } catch (IOException e) {;}
                }
                if (incomingStudents.size() == 1 && connectedCount == Server.numberOfStudents) {
                    Integer lastStudent = incomingStudents.poll();
                    Socket lastSocket = idToSocket.get(lastStudent);
                    try {
                        PrintWriter outStudent = new PrintWriter(lastSocket.getOutputStream(), true);    
                        // tell each student who their partners are 
                        outStudent.println("Student " + lastStudent + " is partnered with themselves ");
                        lastSocket.close(); 
                    } catch (IOException e) {;}
                }

            }
        }
    }
}

