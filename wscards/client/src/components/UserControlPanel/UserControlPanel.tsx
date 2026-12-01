
import React, { useContext } from 'react';
import { Context } from '../App'
import { observer } from 'mobx-react-lite';

import Paper from '@mui/material/Paper';
import UserBadge from './UserBadge';
import Button from '@mui/material/Button';
import { Box } from '@mui/material';
// import FindexLogo from '/FindexLogo.webp';

const UserControlPanel: React.FC = () => {

  const store = useContext(Context);

  return (
    <Paper
      sx={{
        display: 'flex',
        justifyContent: 'space-between',
        alignItems: 'center',
        boxShadow: 3,
        minWidth: '350px',
        padding: 1,
      }}>
      <Box>
        <UserBadge />
      </Box>
      <Box component='img' src='/FindexLogo.png' alt='Логотип' sx={{ height: '35px' }} />
      <Button variant='outlined' sx={{ fontSize: 10, width: '120px', height: '40px' }} size='small' color='error' onClick={() => store.authController.doLogout()}>Выход</Button>
    </Paper>
  );
}

export default observer(UserControlPanel);