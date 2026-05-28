package cz.muni.fi.pb162.traveling;

/**
 * The client (tour participant) has already purchased the tour.
 */
public class DuplicateParticipantException extends TravelAgencyException {
    
    public DuplicateParticipantException() {
    }

    public DuplicateParticipantException(String msg) {
        super(msg);
    }
    
    public DuplicateParticipantException(Throwable cause) {
        super(cause);
    }
    
    public DuplicateParticipantException(String msg, Throwable cause) {
        super(msg, cause);
    }   
}
