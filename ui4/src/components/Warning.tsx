import { ReactNode } from "react";

interface Props {
    children: ReactNode;
}
export default function Warning({ children }: Props) {
    return (
        <div style={{
            padding: '16px',
            backgroundColor: '#f44336',
            color: 'white',
            marginBottom: '15px',
            borderRadius: '5px',
            position: 'relative'
        }}>
            {children} </div>
    )
}
