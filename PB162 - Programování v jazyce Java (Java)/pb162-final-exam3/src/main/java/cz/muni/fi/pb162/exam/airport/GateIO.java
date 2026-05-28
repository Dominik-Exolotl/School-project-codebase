package cz.muni.fi.pb162.exam.airport;

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.io.OutputStreamWriter;
import java.util.Set;

public class GateIO extends Gate {
    
    public GateIO(Set<TravelClass> classes) throws NullPointerException{
        super(classes);
    }

    public void readPassengers(File file) throws IOException{
        try (InputStream is = new FileInputStream(file)) {
            readPassengers(is);
        } catch (IOException e) {
            throw e;
        }
    }

    public void readPassengers(InputStream is) throws IOException{
        System.err.println("got here");
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(is))) {
            if (!reader.ready()){
                System.err.println("Didnt get here");
                throw new IOException();
            }
            String line;
            while ((line = reader.readLine()) != null){
                this.goToGate(line.split(":")[1], this.passengers.getTravelClass(line.split(":")[0]));
                System.out.println(line);
            }
        } catch (IOException e) {
            throw e;
        } catch (Exception e){
            throw new IOException();
        }
    }

    public void writeQueue(OutputStream os) throws IOException{
        try (BufferedWriter writer = new BufferedWriter(new OutputStreamWriter(os))) {
            for (Passenger passenger : this.passengers.getPassengers()){
                writer.write(passenger.getTravelClass().getTitle() + ":" + passenger.getName());
            }
        } catch (Exception e) {
            throw new IOException();
        }
    }

}
