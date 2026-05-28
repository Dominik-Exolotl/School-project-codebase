package cz.muni.fi.pb162.traveling;

/**
 * Hierarchy of exceptions specific for the travel agency.
 */
public class TravelAgencyException extends Exception {

    public TravelAgencyException() {
    }

    public TravelAgencyException(String msg) {
        super(msg);
    }
    
    public TravelAgencyException(Throwable cause) {
        super(cause);
    }
    
    public TravelAgencyException(String msg, Throwable cause) {
        super(msg, cause);
    }
}
