import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.Socket;

/* A simple client class that creates a socket and connects to the server. 
Each socket reads the input from the server, which tells the client who they are paired with 
The socket closes after it receives a response from the server. 
 */

public class Client extends Thread {
    public  void run()  {
        int port = 4444;
        String host = "localhost";
      
        try {
            Socket socket = new Socket(host, port);
            BufferedReader br = new BufferedReader(new InputStreamReader(socket.getInputStream()));
            String str;
            while ((str = br.readLine()) != null) {
                System.out.println(str);
            }
            socket.close();
        } catch (IOException e) {;}
    }
}